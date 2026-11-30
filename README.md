Multithreaded Web Server

Operating Systems – Assignment 1

A multithreaded HTTP web server and client application developed in C++ using Linux socket programming and POSIX threads (Pthreads). The project demonstrates client-server communication, concurrent request processing, file handling, thread management, and performance testing.

---

📌 Project Overview

The purpose of this project is to develop a simple, reliable, and scalable HTTP web server capable of handling multiple client requests simultaneously.

The server processes HTTP GET requests, retrieves requested static files, and sends HTTP responses to connected clients.

A multithreaded client is also developed to simulate multiple users accessing the server concurrently and to evaluate server performance under different workloads.

🎯 Project Objectives

- Implement HTTP client-server communication.
- Develop a multithreaded web server using C++.
- Understand Linux socket programming.
- Implement thread management using Pthreads.
- Apply the Boss-Worker thread model.
- Handle multiple client connections simultaneously.
- Retrieve and transfer static files.
- Implement proper HTTP error responses.
- Prevent unauthorized file access.
- Measure server throughput and performance.

⚙️ Technologies Used

Technology| Purpose
C++| Core programming language
Linux / Ubuntu| Development environment
POSIX Threads| Multithreading
TCP Sockets| Network communication
HTTP/1.1| Request and response protocol
File Handling| Reading and transferring files
Gnuplot| Performance graphs
LaTeX| Technical report preparation

🏗️ System Architecture

The project follows a Boss-Worker thread model.

1. Web Server

The server is responsible for:

- Listening for incoming client connections.
- Accepting client requests.
- Processing HTTP GET requests.
- Locating requested files.
- Sending file contents to clients.
- Returning "404 Not Found" for missing files.
- Closing client connections after completing requests.

2. Boss-Worker Model

Boss Thread

- Accepts incoming connections.
- Assigns requests to available worker threads.

Worker Threads

- Process individual client requests.
- Read requested files.
- Generate HTTP responses.
- Send responses to clients.

Thread Pool

- Maintains reusable worker threads.
- Reduces the overhead of creating threads for every request.
- Supports configurable worker thread counts.

3. Multithreaded Client

The client application:

- Connects to the web server.
- Sends HTTP GET requests.
- Downloads requested files.
- Runs multiple threads simultaneously.
- Counts the total number of bytes received.
- Simulates concurrent users.

✨ Key Features

- Multithreaded HTTP web server.
- Boss-Worker architecture.
- Configurable worker thread pool.
- TCP socket communication.
- HTTP GET request handling.
- Static file delivery.
- HTTP 404 error handling.
- Multithreaded client simulation.
- Runtime configuration of thread counts.
- File transfer and byte counting.
- Performance and load testing.
- Basic file-access security.

📂 Project Structure

Multithreaded-Web-Server/
│
├── server/
│   ├── server.cpp
│   └── server.h
│
├── client/
│   ├── client.cpp
│   └── client.h
│
├── www/
│   └── index.html
│
├── tests/
│   └── test files
│
├── experiments/
│   └── results.txt
│
├── graphs/
│   └── performance.gnuplot
│
├── report/
│   └── report.tex
│
├── README.md
└── .gitignore

Note: This is a suggested directory structure. Adjust filenames according to your actual implementation.

💻 Requirements

Before running the project, make sure you have:

- Ubuntu Linux or another compatible Linux distribution.
- GCC / G++ compiler.
- Pthreads support.
- Basic knowledge of C++ and socket programming.

🔧 Installation

Step 1: Clone the Repository

git clone YOUR_GITHUB_REPOSITORY_URL

Step 2: Open the Project Directory

cd Multithreaded-Web-Server

Step 3: Compile the Server

For a single-file implementation:

g++ -std=c++17 server.cpp -o server -pthread

Step 4: Compile the Client

g++ -std=c++17 client.cpp -o client -pthread

For multi-file implementations, adjust the compilation commands accordingly.

▶️ Running the Project

Start the Web Server

./server PORT_NUMBER

Example:

./server 8080

Run the Client

./client SERVER_IP PORT THREADS REQUESTS

Example:

./client 127.0.0.1 8080 10 20

The commands above illustrate a possible interface. Replace the arguments with those actually implemented in your programs.

🧪 Performance Testing

The project includes experimentation to evaluate server performance under different workloads.

The following factors are considered:

1. Number of client threads.
2. Number of server worker threads.
3. Number of requested files.
4. Different file sizes (KB to MB).
5. Thread scheduling schemes.
6. File caching effects.
7. CPU configurations.
8. Server behavior under heavy workloads.

Performance Metrics

- Total requests completed.
- Total bytes transferred.
- Request handling performance.
- Server throughput.
- Behavior under high concurrency.
- Connection failures and overload handling.

Throughput: The amount of data transferred per unit of time.

📊 Results and Visualization

Experimental results can be recorded and visualized using Gnuplot.

Suggested graphs:

- Throughput vs. Number of Client Threads.
- Throughput vs. Number of Server Threads.
- Throughput vs. File Size.
- Performance vs. Number of Files.
- Comparison of Thread Scheduling Schemes.

Actual performance results should be added after running the experiments.

🔐 Security Considerations

The server should restrict access to files within its permitted document directory.

It should prevent path traversal attacks and unauthorized access to private system files.

📚 Learning Outcomes

Through this project, the following operating system concepts are explored:

- Process and thread management.
- Thread synchronization.
- Concurrent programming.
- Socket programming.
- Client-server architecture.
- Network communication.
- File handling.
- Resource management.
- Performance evaluation.

🚀 Future Improvements

Potential improvements include:

- Support for additional HTTP methods.
- Improved request parsing.
- More advanced error handling.
- Better connection management.
- Improved security mechanisms.
- Performance optimization.
- Enhanced logging and monitoring.
