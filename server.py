#This is a webserver that displays the index.html and runs the C file inside docker
import json
import subprocess
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import urlparse, parse_qs

IMAGE = "netincome:1.0"   # image 
PORT = 8000               # the port: http://localhost:8000

# Routes GET requests for the UI and calculation endpoint.
class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        
        url = urlparse(self.path)

        if url.path == "/":
            self.show_page()
        elif url.path == "/calculate":
            self.calculate(parse_qs(url.query))
        else:
            self.send_error(404)

    # Serves index.html as HTML
    def show_page(self):
        with open("index.html", "rb") as f:
            page = f.read()
        self.send_response(200)                          
        self.send_header("Content-Type", "text/html")   
        self.end_headers()
        self.wfile.write(page)

    # Run: docker run --rm netincome:1.0 <salary> <months>
    def calculate(self, query):
        # Read the two values from the address. If one is missing, it uses ""- empty tests
        salary = query.get("salary", [""])[0]
        months = query.get("months", [""])[0]

        # Pass arguments as a list (no shell) with a 20s timeout to prevent command hanging.
        run = subprocess.run(
            ["docker", "run", "--rm", IMAGE, salary, months],
            capture_output=True, text=True, timeout=20
        )

        # Exit code 0 = success. Anything else = the C program reported an error.
        if run.returncode == 0:
            answer = {"ok": True, "output": run.stdout.strip()}
             # The C program prints a warning on stderr for very small salaries: pass it on to the page
            if run.stderr.strip():
                answer["warning"] = run.stderr.strip()
        else:
            answer = {"ok": False, "output": run.stderr.strip() or "Something went wrong."}

        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.end_headers()
        self.wfile.write(json.dumps(answer).encode())


print("Open http://localhost:%d in your browser (Ctrl+C to stop)" % PORT)
# Listens and keeps running until Ctrl+C is pressed
ThreadingHTTPServer(("localhost", PORT), Handler).serve_forever()
