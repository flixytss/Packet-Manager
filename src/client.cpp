#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fstream>
#include <string>
#include <sstream>
#include <arpa/inet.h>

using namespace std;

int askpacket(string packet_name){
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    cout << "Enter server IP (No IP = Global IP): ";
    string ip;
    getline(cin, ip);
    if(ip.empty())ip = "127.0.0.1";

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        cerr << "Err 1 : Server Not found\n";
        return -1;
    }

    send(clientSocket, packet_name.c_str(), packet_name.size(), 0);

    int32_t filesize_net;
    ssize_t n = recv(clientSocket, &filesize_net, sizeof(filesize_net), 0);
    if (n != sizeof(filesize_net)) {
        cerr << "Err 2\n";
        close(clientSocket);
        return -1;
    }
    int32_t filesize = ntohl(filesize_net);
    if (filesize < 0) {
        cerr << "Err 3\n";
        close(clientSocket);
        return -1;
    }

    ofstream outfile(packet_name + ".deb", ios::binary);
    char buffer[4096];
    int32_t received = 0;
    while (received < filesize) {
        ssize_t bytes = recv(clientSocket, buffer, min(sizeof(buffer), (size_t)(filesize - received)), 0);
        if (bytes <= 0) break;
        outfile.write(buffer, bytes);
        received += bytes;
    }
    outfile.close();

    close(clientSocket);
    return 0;
}

int main(){
    cout << "Enter packet name: ";
    string PacketName;
    getline(cin, PacketName);

    askpacket(PacketName);
    return 0;
}
