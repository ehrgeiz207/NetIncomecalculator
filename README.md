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

## 📋 About the Program

This program accepts two inputs: **Monthly gross salary** and **number of months**.
It then calculates the total net income for the timeframe.
It can be useful for budgeting or for loan calculation.
It is based on the Kenyan Tax system and uses the Kenyan currency (Kenya Shillings(KES))

<img src="https://img.shields.io/badge/-%20-C9973A?style=flat&labelColor=C9973A" width="100%" height="3" alt="" />

## 🧩 Concepts used in the Project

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

## 🧪 Testing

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

## 🚀 Commands & Usage

### 1. Build the Docker Image

Build the `netincome:1.0` image from `Dockerfile`:

```bash
docker build -t netincome:1.0 .
```

### 2. Run Tests

```bash
gcc -Wall -Wextra -o testnetincome testnetincome.c
./testnetincome
./test.sh netincome:1.0
```

### 3. Kubernetes

```bash
minikube image load netincome:1.0
kubectl apply -f Job.yaml
kubectl apply -f Cronjob.yaml
kubectl get jobs,cronjobs,pods
kubectl logs job/netincome-job
```

### 4. Run the webserver. End point http://localhost8000

```bash
python server.py
```

### 5. Run the test-web while the server is running

```bash
./test-web.sh
```

