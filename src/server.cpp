#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

string readFile(int clientSocket, const string& packetname){
    ifstream packet("packets/"+packetname+".deb", ios::binary);
    if(!packet) {
        send(clientSocket, "ERR", 3, 0);
        return "";
    }
    stringstream buf;
    buf << packet.rdbuf();
    return buf.str();
}

int main(){
    while(true){
        int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

        sockaddr_in serverAddress;
        serverAddress.sin_family = AF_INET;
        serverAddress.sin_port = htons(8080);
        serverAddress.sin_addr.s_addr = INADDR_ANY;

        bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));
        listen(serverSocket, 5);

        int clientSocket = accept(serverSocket, nullptr, nullptr);

        char buffer[1024] = { 0 };
        recv(clientSocket, buffer, sizeof(buffer), 0);
        string packetname = buffer;

        ifstream packet("packets/"+packetname+".deb", ios::binary | ios::ate);
        if(!packet) {
            int32_t err = -1;
            err = htonl(err);
            send(clientSocket, &err, sizeof(err), 0);
        } else {
            streamsize filesize = packet.tellg();
            packet.seekg(0, ios::beg);
            int32_t size_net = htonl(static_cast<int32_t>(filesize));
            send(clientSocket, &size_net, sizeof(size_net), 0);

            char filebuf[4096];
            while (filesize > 0) {
                streamsize toread = min(filesize, (streamsize)sizeof(filebuf));
                packet.read(filebuf, toread);
                send(clientSocket, filebuf, toread, 0);
                filesize -= toread;
            }
        }

        close(clientSocket);
        close(serverSocket);
    }
    return 0;
}