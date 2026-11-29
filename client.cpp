  GNU nano 8.7.1                                                                                                 client.cpp                                                                                                           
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

^G Help          ^O Write Out     ^F Where Is      ^K Cut           ^T Execute       ^C Location      M-U Undo         M-A Set Mark     M-] To Bracket   M-B Previous     ◂ Back           ^◂ Prev Word     ^A Home
^X Exit          ^R Read File     ^\ Replace       ^U Paste         ^J Justify       ^/ Go To Line    M-E Redo         M-6 Copy         ^B Where Was     M-F Next         ▸ Forward        ^▸ Next Word     ^E End
