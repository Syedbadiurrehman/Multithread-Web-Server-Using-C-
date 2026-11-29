
#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>
#include <vector>
#include <string>
#include <cstdlib>
#include <chrono>

using namespace std;

struct ThreadArgs {
    string serverIp;
    int port;
    int requestsCount;
    vector<string> files;
    int threadId;
    long long bytesRetrieved;
    int successfulRequests;
    int failedRequests;
};

void* clientWorker(void* arg) {
    ThreadArgs* args = (ThreadArgs*)arg;
    args->bytesRetrieved = 0;
    args->successfulRequests = 0;
    args->failedRequests = 0;

    unsigned int seed = time(nullptr) + args->threadId;

    for (int i = 0; i < args->requestsCount; i++) {
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            args->failedRequests++;
            continue;
        }

        sockaddr_in serverAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(args->port);
        inet_pton(AF_INET, args->serverIp.c_str(), &serverAddr.sin_addr);

        if (connect(sock, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
            close(sock);
            args->failedRequests++;
            continue;
        }

        // Pick a random file from the provided list
        string targetFile = args->files[rand_r(&seed) % args->files.size()];
        if (targetFile[0] != '/') {
            targetFile = "/" + targetFile;
        }

        string httpRequest = "GET " + targetFile + " HTTP/1.1\r\nHost: " + args->serverIp + "\r\nConnection: close\r\n\r\n";
        send(sock, httpRequest.c_str(), httpRequest.size(), 0);

        char buffer[4096];
        long long totalRead = 0;
        int bytes;
        while ((bytes = recv(sock, buffer, sizeof(buffer), 0)) > 0) {
            totalRead += bytes;
        }

        if (totalRead > 0) {
            args->bytesRetrieved += totalRead;
            args->successfulRequests++;
        } else {
            args->failedRequests++;
        }

        close(sock);
    }
    return nullptr;
}

int main(int argc, char* argv[]) {
    if (argc < 6) {
        cout << "Usage: " << argv[0] << " <server_ip> <port> <num_threads> <requests_per_thread> <file1> [file2 ...]" << endl;
        return 1;
    }

    string serverIp = argv[1];
    int port = atoi(argv[2]);
    int numThreads = atoi(argv[3]);
    int requestsPerThread = atoi(argv[4]);

    vector<string> files;
    for (int i = 5; i < argc; i++) {
        files.push_back(argv[i]);
    }

    vector<pthread_t> threads(numThreads);
    vector<ThreadArgs> threadArgs(numThreads);

    auto startTime = chrono::high_resolution_clock::now();

    for (int i = 0; i < numThreads; i++) {
        threadArgs[i].serverIp = serverIp;
        threadArgs[i].port = port;
        threadArgs[i].requestsCount = requestsPerThread;
        threadArgs[i].files = files;
        threadArgs[i].threadId = i + 1;
        pthread_create(&threads[i], nullptr, clientWorker, &threadArgs[i]);
    }

    long long totalBytes = 0;
    int totalSuccess = 0;
    int totalFailed = 0;

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], nullptr);
        totalBytes += threadArgs[i].bytesRetrieved;
        totalSuccess += threadArgs[i].successfulRequests;
        totalFailed += threadArgs[i].failedRequests;
    }

    auto endTime = chrono::high_resolution_clock::now();
    double elapsedSec = chrono::duration<double>(endTime - startTime).count();

    double throughputReq = totalSuccess / elapsedSec;
    double throughputMB = (totalBytes / (1024.0 * 1024.0)) / elapsedSec;

    cout << "=========================================" << endl;
    cout << "Client Threads       : " << numThreads << endl;
    cout << "Requests / Thread    : " << requestsPerThread << endl;
    cout << "Successful Requests  : " << totalSuccess << endl;
    cout << "Failed Requests      : " << totalFailed << endl;
    cout << "Total Bytes Retrieved: " << totalBytes << " bytes" << endl;
    cout << "Total Time Taken     : " << elapsedSec << " seconds" << endl;
    cout << "Throughput (Req/sec) : " << throughputReq << " req/s" << endl;
    cout << "Throughput (MB/sec)  : " << throughputMB << " MB/s" << endl;
    cout << "=========================================" << endl;

    return 0;
}
