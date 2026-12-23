# DevShell Portfolio

**An interactive, terminal-driven developer portfolio powered by C++ and React.**

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus&logoColor=white)
![React](https://img.shields.io/badge/React-Frontend-61DAFB?logo=react&logoColor=black)
![TypeScript](https://img.shields.io/badge/TypeScript-3178C6?logo=typescript&logoColor=white)
![Docker](https://img.shields.io/badge/Docker-2496ED?logo=docker&logoColor=white)
![Nginx](https://img.shields.io/badge/Nginx-Reverse_Proxy-009639?logo=nginx&logoColor=white)
![Vercel](https://img.shields.io/badge/Vercel-Hobby-000000?logo=vercel&logoColor=white)

**[Live Demo — devshell-portfolio.vercel.app](https://devshell-portfolio.vercel.app)** · [GitHub Repository](https://github.com/omarii20/DevShell_Portfolio)

## Overview

DevShell Portfolio is a personal developer portfolio inspired by the Linux terminal. Instead of relying exclusively on conventional navigation, visitors can explore professional experience, technical skills, education, projects, and contact information through interactive commands.

The application combines a React frontend with a native C++20 backend, a reusable command engine, and a containerized deployment architecture. The terminal is a controlled application interface, not an operating-system shell: commands are explicitly registered and do not execute arbitrary system commands.

## Project Objectives

The project was designed both as a professional portfolio and as a hands-on software engineering learning experience:

- Strengthen practical C++ skills through objects, classes, references, smart pointers, inheritance, and runtime polymorphism.
- Apply object-oriented design, RAII, ownership semantics, STL containers, and algorithms in a real application.
- Build a reusable command engine independent of its CLI and HTTP interfaces.
- Integrate a native C++ backend with a modern TypeScript frontend through REST APIs.
- Understand Linux networking, loopback interfaces, port binding, reverse proxies, and container isolation.
- Build a compact production image using multi-stage Docker builds.
- Practice Linux process management, signal handling, and graceful shutdown.
- Deploy a complete application to the cloud using Git-based automatic deployments.

## Features

- Interactive terminal powered by xterm.js, with formatted output and clickable URLs.
- Ten registered commands backed by the C++ command engine.
- Standalone native CLI for local interaction with the same engine.
- Responsive developer profile and featured project cards.
- Downloadable résumé and links to professional profiles.
- Centralized portfolio data stored in JSON, without a database.
- REST API input validation and structured responses.

### Available Commands

| Command | Description |
| --- | --- |
| `help` | List available commands |
| `about` | Display developer profile information |
| `skills` | Display technical skills by category |
| `projects` | Explore projects and project details |
| `experience` | Display professional experience |
| `education` | Display academic qualifications |
| `certifications` | Display professional training and certifications |
| `contact` | Display contact information |
| `resume` | Display résumé download information |
| `neofetch` | Display developer information and DevShell ASCII art |

The browser terminal also supports `clear` and Ctrl+C for local terminal interaction. The native CLI supports `exit`.

## System Architecture

```mermaid
flowchart TD
    U[Browser / xterm.js] -->|HTTPS| V[Vercel CDN and routing]
    V --> N
    subgraph Container[Single Docker Container]
        N[Nginx :80]
        N -->|Static files| F[React production build]
        N -->|Reverse proxy /api/*| H[Crow HTTP server 127.0.0.1:8080]
        H --> E[C++ Command Engine]
        H --> R[Portfolio Repository]
        E --> R
        R --> J[(portfolio.json)]
    end
```

Nginx serves the compiled frontend and forwards API requests to Crow over the container's loopback interface. Crow processes commands and retrieves portfolio data. The browser uses relative API URLs, keeping frontend and backend under the same public origin.

## Technology Stack

| Layer | Technologies |
| --- | --- |
| Frontend | React, TypeScript, Vite, Tailwind CSS, xterm.js |
| Backend | C++20, Crow, standalone Asio, nlohmann/json |
| Build system | CMake, GCC, npm |
| Data | JSON |
| Infrastructure | Docker, Debian Linux, Nginx, Bash |
| Deployment | Vercel Container Runtime, Hobby plan, GitHub |
| Version control | Git, GitHub |

## C++ Backend Design

The backend separates command parsing, execution, registration, and data access. The same core static library is linked into two independent executables.

```mermaid
flowchart TD
    CLI[devshell_cli] --> Core[devshell_core static library]
    HTTP[devshell_server / Crow] --> Core
    Core --> P[CommandParser]
    Core --> G[CommandRegistry]
    Core --> E[CommandEngine]
    G --> E
    E -->|Owns commands via unique_ptr| C[Command interface]
    C --> PC[PortfolioCommand and concrete commands]
    PC --> R[PortfolioRepository]
    R --> J[portfolio.json]
```

| Concept | Application in DevShell |
| --- | --- |
| Encapsulation | Private command registry and repository data |
| Abstraction | Abstract `Command` interface with virtual execution |
| Inheritance | Specialized commands derived from shared base classes |
| Polymorphism | Dispatch through the common command interface |
| Smart pointers | `std::unique_ptr<Command>` for exclusive command ownership |
| RAII | Automatic resource cleanup through object lifetimes and standard library types |
| References and const correctness | Non-owning access to shared repository and engine objects |
| STL | `std::unordered_map`, `std::vector`, strings, sorting and search algorithms |
| Command pattern | Individual command implementations registered with a central engine |
| Modular compilation | Reusable static library linked into CLI and HTTP executables |

This design keeps business logic independent of the presentation and transport layers. New commands can be implemented and registered without redesigning the terminal or HTTP routing.

## Data-Driven Architecture & Extensibility

DevShell Portfolio follows a **data-driven architecture**, using `data/portfolio.json` as the **Single Source of Truth (SSOT)** for portfolio content.

The C++ backend loads portfolio data and exposes it through REST APIs, while the React frontend dynamically renders the information received from the server.

### Adding a New Project

Adding a new project requires only updating the `projects` array in `portfolio.json`. No modifications to the C++ backend or React frontend are required.

The system automatically:

- Displays the new project in the project cards.
- Includes it in Featured Projects when `featured` is set to `true`.
- Includes it in the View All Projects section.
- Makes it accessible through the `projects <id>` terminal command.
- Updates the total project count displayed by `neofetch`.

The same approach applies to skills, experience, education, certifications, and other portfolio information supported by the existing data structure.

After merging changes into the `main` branch, Vercel automatically builds and deploys the updated application.

### Architecture Benefits

- Single Source of Truth (SSOT)
- Separation of data and application logic
- Dynamic content rendering
- Easy maintenance and extensibility
- No hardcoded project cards
- Reduced code duplication
- No database required

## REST API

| Method | Endpoint | Purpose |
| --- | --- | --- |
| GET | `/api/terminal/commands` | List registered commands |
| POST | `/api/terminal/execute` | Execute a registered command |
| GET | `/api/portfolio/profile` | Retrieve developer profile |
| GET | `/api/portfolio/projects` | Retrieve project information |

Example request:

```bash
curl -X POST https://devshell-portfolio.vercel.app/api/terminal/execute \
  -H 'Content-Type: application/json' \
  -d '{"command":"about"}'
```

Command execution responses contain a `success` flag and an `output` string. The HTTP layer validates JSON input, command registration, and request size. Command-specific usage messages may be returned in the output of a successfully dispatched command.

## Project Structure

```text
DevShell_Portfolio/
├── backend/
│   ├── include/              # C++ interfaces and headers
│   ├── src/                  # Engine, commands, CLI and HTTP server
│   └── CMakeLists.txt
├── data/
│   └── portfolio.json        # Central portfolio data
├── frontend/
│   ├── public/               # Static assets and résumé
│   ├── src/                  # React components, types and API services
│   ├── package.json
│   └── vite.config.ts
├── nginx/
│   └── nginx.conf
├── Dockerfile
├── .dockerignore
├── entrypoint.sh
├── vercel.json
└── README.md
```

## Docker Architecture

The production image is built in three stages. Build tools and source dependencies are excluded from the final runtime image.

```mermaid
flowchart LR
    F[Stage 1: Node.js 22] -->|npm ci and build| A[Frontend dist]
    B[Stage 2: Debian + GCC + CMake] -->|Release build| S[devshell_server]
    A --> R[Stage 3: Debian runtime]
    S --> R
    D[JSON + Nginx config + entrypoint] --> R
    R --> I[Production Docker image]
```

| Stage | Responsibility |
| --- | --- |
| Frontend builder | Install locked npm dependencies and compile React/TypeScript assets |
| Backend builder | Install C++ build dependencies and compile the Crow server in Release mode |
| Runtime | Include Nginx, the compiled server, static frontend assets, JSON data, and runtime libraries |

### Two Servers, One Container

The production container runs two independent HTTP server processes, not two separate containers. Nginx is the public-facing entry point, while Crow listens only on the internal loopback interface.

```mermaid
flowchart TD
    B[Local browser] -->|127.0.0.1:8088| D[Docker published port]
    D -->|Container port 80| N
    subgraph C[Container network namespace]
        N[Nginx 0.0.0.0:80]
        N -->|Serve files| F[Frontend dist]
        N -->|HTTP /api/*| H[Crow 127.0.0.1:8080]
    end
```

| Address | Purpose |
| --- | --- |
| `127.0.0.1:8088` | Published port on the local Docker host |
| `0.0.0.0:80` | Nginx listener inside the container |
| `127.0.0.1:8080` | Internal Crow listener inside the container |

The host and container have separate loopback interfaces. Crow is not directly exposed through the container's network interface. In local testing, Nginx responded through the container IP while direct connections to Crow's port were refused.

### Process Management and Graceful Shutdown

The Bash entrypoint runs as PID 1 and coordinates both server processes. It validates the Nginx configuration, starts Crow and Nginx, records their PIDs, and monitors them with `wait -n`.

On SIGTERM or SIGINT, the script requests Crow termination with SIGTERM and graceful Nginx shutdown with SIGQUIT, then waits for both processes. If a server exits independently, the script stops the remaining service and exits with the captured status.

This approach demonstrates signal handling and process lifecycle management. It does not provide independent service scaling or guarantee that every in-flight API request completes during shutdown.

### Local Runtime Measurements

| Metric | Observed result |
| --- | ---: |
| Final Docker image size | 91.5 MB |
| Idle container memory usage | 19.18 MiB |
| Idle CPU snapshot | 0.00% |
| Container shutdown exit code | 0 |

These are observations from a local Linux Docker run, not cloud resource measurements or load-test benchmarks. The shutdown logs confirmed that Crow closed its acceptor and I/O services before exiting.

## Local Development

### Prerequisites

- Linux or a compatible development environment
- C++20-capable compiler, CMake 3.20+, Make and Git
- Standalone Asio and nlohmann/json development headers
- Node.js 22.12+ and npm
- Docker for containerized execution

Clone the repository:

```bash
git clone https://github.com/omarii20/DevShell_Portfolio.git
cd DevShell_Portfolio
```

On Debian/Ubuntu, install the backend build dependencies:

```bash
sudo apt update
sudo apt install g++ make cmake git libasio-dev nlohmann-json3-dev
```

### Build and Run the Backend

```bash
cd backend
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/devshell_server
```

The HTTP server listens on `127.0.0.1:8080`. Crow is retrieved by CMake FetchContent. Run the executable from the `backend` directory so that its relative data path resolves correctly.

To use the standalone CLI instead:

```bash
./build/devshell_cli
```

### Run the Frontend

In a separate terminal, from the repository root:

```bash
cd frontend
npm ci
npm run dev
```

Open [http://localhost:5173](http://localhost:5173). The Vite development proxy forwards `/api` requests to the local Crow server.

## Docker Build & Run

From the repository root:

```bash
docker build -t devshell-portfolio:latest .
docker run -d --name devshell-portfolio \
  -p 127.0.0.1:8088:80 devshell-portfolio:latest
```

Open [http://localhost:8088](http://localhost:8088).

Inspect the running container:

```bash
docker logs devshell-portfolio
docker top devshell-portfolio
docker stats --no-stream devshell-portfolio
docker exec devshell-portfolio ss -lntp
```

Test the API through Nginx:

```bash
curl http://localhost:8088/api/terminal/commands
```

Stop the container and inspect its exit status:

```bash
docker stop devshell-portfolio
docker inspect --format='Status={{.State.Status}} ExitCode={{.State.ExitCode}}' devshell-portfolio
```

Use `docker start devshell-portfolio` to restart the existing container, or remove the stopped container with `docker rm devshell-portfolio` before creating another container with the same name.

## Cloud Deployment

DevShell Portfolio is deployed to Vercel using its Container application preset on the Hobby plan, suitable for this personal, non-commercial project within the plan's included usage limits.

The root-level `vercel.json` selects the container framework:

```json
{
  "framework": "container"
}
```

Vercel is connected directly to the GitHub repository, with the repository root selected as the build context and `main` tracked as the production branch.

```mermaid
flowchart LR
    L[Local development] -->|Git push / merge| G[GitHub main]
    G -->|Automatic deployment| V[Vercel build]
    V --> D[Docker image]
    D --> P[Production deployment]
    P --> U[Public HTTPS URL]
```

A push to `main` triggers a new production deployment. This workflow was verified by updating the frontend page title and deploying the change through GitHub.

The project uses Vercel's provided domain and HTTPS, without requiring a custom domain or a paid plan at the time of deployment. Cloud usage remains subject to the platform's current limits and policies.

## Engineering Decisions

| Decision | Rationale |
| --- | --- |
| C++ instead of a conventional JavaScript backend | Practice native software engineering and reusable object-oriented design |
| Crow instead of implementing HTTP over raw sockets | Focus on application architecture while using an established HTTP framework |
| JSON instead of a database | Keep read-oriented portfolio data simple and avoid unnecessary infrastructure |
| React and Vite | Provide a lightweight client-side interface and fast development workflow |
| Nginx in front of Crow | Separate static asset delivery from API processing and practice reverse proxy configuration |
| Single runtime container | Simplify deployment while learning process supervision and internal networking |
| Multi-stage builds | Reduce runtime image size and exclude build tools |
| Vercel Hobby | Deploy a personal portfolio using included hosting resources and Git integration |

## Author

**Mohamed Omari — Software Engineer**

Focused on software engineering, full-stack development, and automation.

[GitHub](https://github.com/omarii20) · [LinkedIn](https://www.linkedin.com/in/mohamed-omarii-225790128/) · [Live Portfolio](https://devshell-portfolio.vercel.app)

---

*Built as a practical exploration of C++ software design, modern web development, Linux infrastructure, and cloud deployment.*
