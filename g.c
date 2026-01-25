#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <unistd.h>
int main(){
	char buffer[200];
	int len = readlink("/proc/self/exe", buffer, 199);
	printf("%s\n", buffer);

	for (int i = strlen(buffer)-1; i>=0; i--) {
	if (buffer[i] == '/') {
			break;
	}
		buffer[i] = 0;
	}
	
	DIR* dir = opendir(buffer);
if(!dir){
		printf("failed\n");
	}

	else {
	printf("success");
	}
}
