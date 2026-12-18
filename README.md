<div align="center">

<h1><span style="color:#7B1E2B">NET-INCOME-CALCULATOR</span></h1>

<p>
  <img src="https://img.shields.io/badge/C-7B1E2B?style=for-the-badge&logo=c&logoColor=white" alt="C" />
  <img src="https://img.shields.io/badge/Docker-C9973A?style=for-the-badge&logo=docker&logoColor=white" alt="Docker" />
  <img src="https://img.shields.io/badge/Kubernetes-7B1E2B?style=for-the-badge&logo=kubernetes&logoColor=white" alt="Kubernetes" />
  <img src="https://img.shields.io/badge/Git-C9973A?style=for-the-badge&logo=git&logoColor=white" alt="Git" />
  <img src="https://img.shields.io/badge/GitHub_Actions-7B1E2B?style=for-the-badge&logo=githubactions&logoColor=white" alt="GitHub Actions" />
  <img src="https://img.shields.io/badge/Python-C9973A?style=for-the-badge&logo=python&logoColor=white" alt="Python" />
</p>

**Jaden Mburu Muthoni**  
jmuthoni@constructor.university  
Software Development Project 2026.

<br />

<img src="architecture.jpeg" alt="Net Income Calculator Architecture" width="850" />

</div>

<br />

<img src="https://img.shields.io/badge/-%20-C9973A?style=flat&labelColor=C9973A" width="100%" height="3" alt="" />

##  About the Program

This program accepts two inputs: **Monthly gross salary** and **number of months**.
It then calculates the total net income for the timeframe.
It can be useful for budgeting or for loan calculation.
It is based on the Kenyan Tax system and uses the Kenyan currency (Kenya Shillings(KES))

<img src="https://img.shields.io/badge/-%20-C9973A?style=flat&labelColor=C9973A" width="100%" height="3" alt="" />

##  Concepts used in the Project

### 🌿 Git

Git is a version control system. It helps to keep track of files, changes, the owners of the changes and marks merge conflicts. It has many advantages including:

1. **Enables collaborative coding** - Allows for different people to work on the code in independent lines of development(branches) and merge them together without overwriting each other's files.
2. **Allows for tracking of changes** and detects merge conflicts.
3. **Helps maintain a clean version of code that is stable** by allowing people to test ideas or new features in different branches before committing them.
4. **Keeps a snapshot** of previous versions of code.

> In this project, git tracks my files and changes.

### 🐳 Docker

Docker is a platform and set of tools for building, packaging, distributing, and running software inside containers.
A container is a standard unit of software that packages code and all its dependencies that it needs to run.
Therefore, docker allows for an app or a piece of software to run on different machines or computers without having to install anything, despite running different operating systems.
The dockerfile contains all the instructions and commands needed to build and image.

### ☸️ Kubernetes

Kubernetes is an orchestration tool for containers.
It automatically manages containers which includes starting them, connecting them, scaling them through systems such as the Horizontal Pod Autoscaler, Vertical Pod Autoscaler or Cluster Autoscaler, and fixing them when they break.

The smallest deployable unit is a **pod** which may contain one or more containers. The pods are ephemeral meaning that they are self-healing. Whenever one breaks, another one is created but maintains the same address.

A **job** is task that runs once and terminates. The `Job.yaml` file in this project runs one instance of the netincome calculator with defined arguments. The job also sets limits for resources such as cpu and memory.

A **Cronjob** is a periodic job. The `CronJob.yaml` file in this project schedules a job for every 10 minutes. It keeps a log of 5 successful runs and in case on failure it stores only one instance.

<img src="https://img.shields.io/badge/-%20-C9973A?style=flat&labelColor=C9973A" width="100%" height="3" alt="" />

##  Testing

### `test.sh` (End-to-End Docker Tests)

Runs shell-based end-to-end checks against a built Docker image.

- Verifies exit code 0 and exact stdout for valid inputs
- Verifies a non-zero exit code for invalid input

The tests are:

1. **Valid inputs for salary and months** - Verifies exit code 0
2. **Salaries with decimals** - To check rounding off
3. **Invalid argument count** e.g 1 or 3 arguments instead of 2
4. **Zero values for salary and months** - 0 KES salary accepted but 0 months denied
5. **Negative numbers as inputs** - should all be invalid
6. **Text entered as inputs** instead of numbers

### `testnetincome.c` (C Test)

Compiles `netincome.c` and runs automated checks across multiple test dimensions at the level of the C file including:

1. unit tests on internal functions
2. smoke
3. sanity
4. regression checks
5. input validation
6. security/command-rejection checks
7. performance timing

Finally, it prints a summary of passed, failed, and skipped tests and returns 0 on success or 1 on failure for CI pipelines.

### `test-web.sh` (End-to-End Web & API Tests)

Runs curl checks against the live web server at `http://localhost:8000` across 10 test cases.

Verifies that:

1. The root path loads the calculator page
2. Valid and edge-case inputs produce the expected result
3. invalid inputs respond with `"ok": false`.

Prints PASS/FAIL results for each check.

### ⚙️ GitHub Actions

GitHub Actions runs the project's checks automatically on a fresh virtual machine for each job using the workflows in `.github/workflows/`. In the **Actions** tab, a green tick means all checks passed, while a red cross indicates a failure.

* **`.github/workflows/ci.yml`** (`CI`) runs four sequential jobs:
  * **`lint`** — checks `Dockerfile` with Hadolint for errors.
  * **`build-and-test`** — builds the `netincome:1.0` image, runs `test.sh`, and uploads the test output and image artifact.
  * **`kubernetes-test`** — loads the built image into a cluster and verifies the Kubernetes `Job` and `CronJob`.
  * **`publish`** — pushes image tags to the container registry on pushes to `main` after earlier checks pass.
* **`.github/workflows/ci-website.yml`** (`CI Website`) — builds the image, starts the web server, and runs `test-web.sh` against the live endpoints, uploading the test results artifact.

<img src="https://img.shields.io/badge/-%20-C9973A?style=flat&labelColor=C9973A" width="100%" height="3" alt="" />

## How to Run the Project

| Part | What you do | Needs |
|------|-------------|-------|
| 1 | Run the C program directly | gcc |
| 2 | Build the Docker image, run it, run `test.sh` | Docker Desktop running |
| 3 | Run the C tests | gcc (and the image, for the integration test) |
| 4 | Run on Kubernetes | The image from Part 2 |
| 5 | Run the website and its tests | The image from Part 2 |
| 6 | Clean up | Everything above |
| 7 | Git and GitHub Actions | A GitHub account |

### Part 1 - Run the C program directly (no Docker)

1. Compile it: `gcc -o netincome netincome.c `
2. Run it with the values as arguments:
   - Mac / Linux / WSL: `./netincome 50000 12`
   - Windows (Command Prompt or Git Bash): `./netincome 50000 12`

   Expected output: `Total net income : KES 468349.80`
3. Or run it without arguments and type the values when asked: `./netincome`
4. Try bad input: `./netincome abc 2`. It prints an error and stops.
5. Try a very small salary: `./netincome 50 1`. It prints a warning that the salary does not cover the minimum contributions, then a negative total.

### Part 2 - Docker

Open **Docker Desktop** first and wait until it says it is running. Check with `docker ps`.

1. Build the image: `docker build -t netincome:1.0 .`
2. Run it: `docker run --rm netincome:1.0 50000 12`

   Expected output: `Total net income : KES 468349.80`
3. Run it interactively (it asks for the values): `docker run --rm -it netincome:1.0`
4. Try bad input: `docker run --rm netincome:1.0 abc 2`
5. Check the image size: `docker images netincome:1.0`
6. Run the Docker tests: `bash test.sh`. All tests should pass.

If you change `netincome.c`, rebuild the image (step 1) before running anything that uses Docker. The image keeps a copy of the old code until you do.

### Part 3 - The C tests

1. Compile the test file: `gcc -o testnetincome testnetincome.c `
2. Run it: `./testnetincome`

All tests should pass. The integration test needs the image from Part 2. The system and API tests need the website from Part 5, and are skipped if it is not running. The end-to-end test is always skipped, because you do it by hand in a browser . Running the C tests again after Part 5, with the server running, makes the system and API tests run too.

### Part 4 - Kubernetes

1. Start the cluster: `minikube start`
2. Check it: `kubectl get nodes`. The node should say `Ready`.
3. Copy the image into the cluster: `minikube image load netincome:1.0`
4. Run the Job: `kubectl apply -f Job.yaml`
5. Read the result: `kubectl logs job/netincome-job`

   Expected output: `Total net income : KES 468349.80`
6. Check it finished: `kubectl get jobs`. It should say `Complete`.
7. Run the CronJob: `kubectl apply -f CronJob.yaml`, then `kubectl get cronjob`
8. Start one run by hand instead of waiting 10 minutes:
   `kubectl create job netincome-manual --from=cronjob/netincome-cron`
9. Read its result: `kubectl logs job/netincome-manual`

   Expected output: `Total net income : KES 39029.15`

To run a Job again with new values, edit `args` in `Job.yaml`, then delete it with `kubectl delete -f Job.yaml` and apply it again. A Job is immutable.


### Part 5 - The website

Keep Docker Desktop running and make sure the image is built (Part 2). Use two terminals.

1. **Terminal 1:** start the server: `python server.py` 
2. **Terminal 2:** run the website tests: `bash test-web.sh`. All tests should pass.
3. **Terminal 2:** run the C tests again with the server running: `./testnetincome`. Now only the end-to-end test is skipped.
4. **Browser (the end-to-end test):** open `http://localhost:8000` and check three things.
   - `50000` and `12` shows `KES 468,349.80`.
   - `50` and `1` shows the result and an amber warning that the salary does not cover the minimum contributions.
   - `abc` as the salary shows a red error box.

If you change `netincome.c` or `server.py`, rebuild the image (Part 2, step 1) and restart the server with Ctrl+C then `python3 server.py`. Close the calculator's browser tab while running the tests, because an open tab can slow the server down.

### Part 6 - Clean up

1. Stop the server: press **Ctrl+C** in Terminal 1.
2. Remove the Kubernetes objects: `kubectl delete -f Job.yaml -f CronJob.yaml`, then `kubectl delete job netincome-manual`
3. Check nothing is left: `kubectl get jobs`
4. Optional: stop the cluster with `minikube stop`.

### Part 7 - Git and GitHub Actions (last)

Do this once everything above works.

**First time only:**

1. Create the repository: `git init`, then `git branch -M main`
2. Check that `.gitignore` is present. It keeps compiled programs and test output out of the repository.
3. Make the first commit: `git add .`, then `git commit -m "Initial commit"`
4. Create an empty repository on GitHub (no README, no .gitignore).
5. Connect it: `git remote add origin <your-repo-url>`. Check with `git remote -v`.
6. Push: `git push -u origin main`

**Every time after that:**

1. See what changed: `git status`
2. `git add .`
3. `git commit -m "A short description of the change"`
4. `git push`

**Check the pipelines:**

1. Open your repository on GitHub and click the **Actions** tab.
2. Wait for **CI** and **CI Website** to finish. A green tick means passed and a red cross means failed.
3. If one fails, click the run, click the red job, and expand the red step to read the error.
4. In **CI**, find the 4 jobs: `lint`, `build-and-test`, `kubernetes-test` and `publish`. Download the `build-output` artifact to see `test-results.txt`.
5. After a push to `main`, the image appears in the **Packages** section of your GitHub profile or repository.
