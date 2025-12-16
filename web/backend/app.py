from flask import Flask, request, send_file
from flask_cors import CORS
import subprocess
import os

app = Flask(__name__)
CORS(app)   

UPLOAD = "uploads"
OUTPUT = "output"
os.makedirs(UPLOAD, exist_ok=True)
os.makedirs(OUTPUT, exist_ok=True)

@app.route("/encode", methods=["POST"])
def encode():
    file = request.files["file"]
    in_path = os.path.join(UPLOAD, file.filename)
    out_path = os.path.join(OUTPUT, file.filename + ".huff")

    file.save(in_path)
    subprocess.run(["./huffman", "encode", in_path, out_path])

    return send_file(out_path, as_attachment=True)

@app.route("/decode", methods=["POST"])
def decode():
    file = request.files["file"]
    in_path = os.path.join(UPLOAD, file.filename)
    out_path = os.path.join(OUTPUT, "decoded.txt")

    file.save(in_path)
    subprocess.run(["./huffman", "decode", in_path, out_path])

    return send_file(out_path, as_attachment=True)

app.run(debug=True)
