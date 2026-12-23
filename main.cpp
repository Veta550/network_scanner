#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

bool pingHost(const string &ip) {
	string cmd = "ping -c 1 -W 1" + ip + ">/dev/null 2>&1";
	return system(cmd.c_str()) == 0;
}

bool scanPort(const string &ip, int port) {
	int sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock < 0) {
		return false;
	}

	sockaddr_in addr{};
	addr.sin_family = AF_INET;
	addr.sin_port=htons(port);
	inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);
	bool open = connect(sock, (sockaddr*)&addr, sizeof(addr)) == 0;
	close(sock);
	return open;
}

int main() {
	string base = "10.57.166.";
	vector<int> ports = {8080, 8081, 8082};
	for (int i = 170; i <= 170; i++) {
		string ip = base + to_string(i);
		for (int p : ports) {
			if (scanPort(ip, p)) {
				cout << "[UP]" << ip << " post" << p << " open\n";
			}
		}
	}
	cout << "Scan complete" << endl;
}
