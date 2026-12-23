#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>



int main(void) {

	int server_fd = socket(AF_INET, SOCK_STREAM, 0);

	if (server_fd == -1) {
		perror("Socket creation failed");
		return 1;
	}

	struct sockaddr_in address = {0};

	address.sin_family = AF_INET;
	address.sin_port = htons(8080);
	address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

	if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) == -1) {
		perror("Bind failed");
		close(server_fd);
		return 1;
}
	if (listen(server_fd, 10) == -1) {
		perror("Listen failed");
		close(server_fd);
		return 1;
}

int client_fd = accept(server_fd, NULL, NULL);

if      (client_fd == -1) {
	perror("Accept Failed");
	close(server_fd);
	return 1;
}
	printf("Client connected!\n");
	
	char request[1024] = {0};
	
	ssize_t bytes_received = recv(client_fd, request, sizeof(request) - 1, 0);

	if (bytes_received == -1) {
		perror("Receive failed");
		close(client_fd);
		close(server_fd);
		return 1;
}	
	
	printf("HTTP Request:\n%s\n", request);
	close(server_fd);	
	close(client_fd);

return 0;
}
