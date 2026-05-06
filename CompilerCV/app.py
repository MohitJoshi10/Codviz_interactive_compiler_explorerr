from flask import Flask, request, jsonify, send_file, render_template
from flask_cors import CORS
import subprocess
import tempfile
import os

app = Flask(__name__)
CORS(app)

@app.route('/')
def index():
    return send_file('frontend.html')

@app.route('/compile', methods=['POST'])
def compile_code():
    code = request.json.get('code', '')
    with tempfile.NamedTemporaryFile(delete=False, mode='w', suffix='.txt') as f:
        f.write(code)
        fname = f.name
    result = {'tokens': '', 'ast': '', 'semantics': '', 'tac': '', 'exec': '', 'dot': '', 'symtab': ''}
    try:
        proc = subprocess.run(['./compiler', fname, '--dot'], capture_output=True, text=True, timeout=10)
        output = proc.stdout
        print("=== RAW COMPILER OUTPUT ===")
        print(output)
        print("===========================")
        token_lines = [line for line in output.splitlines() if line.startswith('TOKEN:')]
        if token_lines:
            result['tokens'] = '\n'.join(token_lines)
        else:
            result['tokens'] = 'No tokens found.'
        if 'AST:' in output:
            result['ast'] = output.split('AST:')[1].split('Symbol Table:')[0].strip()
        if 'Semantic analysis:' in output:
            result['semantics'] = output.split('Semantic analysis:')[1].split('Semantic analysis complete.')[0].strip()
        if 'Three-Address Code (TAC):' in output:
            result['tac'] = output.split('Three-Address Code (TAC):')[1].split('Final variable values:')[0].strip()
        if 'Final variable values:' in output:
            result['exec'] = output.split('Final variable values:')[1].strip()
        if 'Symbol Table:' in output:
            # Extract symbol table section
            symtab_section = output.split('Symbol Table:')[1]
            # Try to end at the next section (Semantic analysis or AST or Three-Address Code)
            for marker in ['Semantic analysis:', 'AST:', 'Three-Address Code (TAC):']:
                if marker in symtab_section:
                    symtab_section = symtab_section.split(marker)[0]
                    break
            result['symtab'] = symtab_section.strip()
        dotfile = 'ast.dot'
        if os.path.exists(dotfile):
            with open(dotfile) as df:
                result['dot'] = df.read()
            os.remove(dotfile)
    except Exception as e:
        result['ast'] = f'Error: {e}'
    finally:
        os.remove(fname)
    return jsonify(result)

@app.route('/ast_image', methods=['GET'])
def get_ast_image():
    img_path = 'ast.png'
    if os.path.exists(img_path):
        return send_file(img_path, mimetype='image/png')
    else:
        return jsonify({'error': 'AST image not found'}), 404

if __name__ == '__main__':
    app.run(debug=True) 