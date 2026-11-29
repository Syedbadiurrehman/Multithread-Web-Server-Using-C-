
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fstream>
#include <sstream>
#include <pthread.h>
#include <queue>
#include <cstdlib>

using namespace std;

struct ClientInfo {
    int socket;
    int id;
};

queue<ClientInfo> clientQueue;
pthread_mutex_t queueMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t queueCond = PTHREAD_COND_INITIALIZER;

void handleClient(ClientInfo client) {
    int clientSocket = client.socket;
    int clientId = client.id;

    char buffer[4096] = {};
    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytesReceived > 0) {
        string request(buffer);
        stringstream requestStream(request);
        string method, path, version;
        requestStream >> method >> path >> version;

        if (method != "GET" || path.empty()) {
            string body = "<h1>400 Bad Request</h1>";
            string response = "HTTP/1.1 400 Bad Request\r\nContent-Type: text/html\r\nContent-Length: " + to_string(body.size()) + "\r\n\r\n" + body;
            send(clientSocket, response.c_str(), response.size(), 0);
            close(clientSocket);
            return;
        }

        // Security Check: Prevent directory traversal (e.g., /../private)
        if (path.find("..") != string::npos) {
            string body = "<h1>403 Forbidden: Access Denied</h1>";
            string response = "HTTP/1.1 403 Forbidden\r\nContent-Type: text/html\r\nContent-Length: " + to_string(body.size()) + "\r\n\r\n" + body;
            send(clientSocket, response.c_str(), response.size(), 0);
            close(clientSocket);
            return;
        }

        if (path == "/") {
            path = "/index.html";
        }

        // Serve files relative to current directory (.)
        string requestedFile = "." + path;

        ifstream file(requestedFile, ios::binary);
        if (!file.is_open()) {
            string body = "<h1>404 Not Found</h1>";
            string response = "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\nContent-Length: " + to_string(body.size()) + "\r\n\r\n" + body;
            send(clientSocket, response.c_str(), response.size(), 0);
        } else {
            stringstream content;
            content << file.rdbuf();
            string fileData = content.str();
            file.close();

            string response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: " + to_string(fileData.size()) + "\r\n\r\n" + fileData;
            send(clientSocket, response.c_str(), response.size(), 0);
        }
    }

    close(clientSocket);
}

void* workerThread(void* arg) {
    while (true) {
        pthread_mutex_lock(&queueMutex);

        while (clientQueue.empty()) {
            pthread_cond_wait(&queueCond, &queueMutex);
        }

        ClientInfo client = clientQueue.front();
        clientQueue.pop();

        pthread_mutex_unlock(&queueMutex);

        handleClient(client);
    }
    return nullptr;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Usage: " << argv[0] << " <port> <num_threads>" << endl;
        return 1;
    }

    int port = atoi(argv[1]);
    int numThreads = atoi(argv[2]);

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("Socket creation failed");
        return 1;
    }

    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        perror("Bind failed");
        return 1;
    }

    if (listen(serverSocket, 128) < 0) {
        perror("Listen Failed");
        return 1;
    }
    cout << "Server listening on port " << port << " with " << numThreads << " worker threads..." << endl;

    // Set System Scope for independent OS thread scheduling
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);

    for (int i = 0; i < numThreads; i++) {
        pthread_t worker;
        pthread_create(&worker, &attr, workerThread, nullptr);
        pthread_detach(worker);
    }
    pthread_attr_destroy(&attr);

    int clientCounter = 0;

    while (true) {
        int clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket < 0) {
            perror("Accept Failed");
            continue;
        }

        clientCounter++;

        pthread_mutex_lock(&queueMutex);
        clientQueue.push({clientSocket, clientCounter});
        pthread_cond_signal(&queueCond);
        pthread_mutex_unlock(&queueMutex);
    }

    close(serverSocket);
    return 0;
}
