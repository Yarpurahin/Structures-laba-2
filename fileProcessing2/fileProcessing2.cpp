#include <string.h>
#include <ctype.h>
#include <iostream>
using namespace std;

FILE* f1, * f2;

void files() {
	fopen_s(&f1, "file1.txt", "r");
	if (!f1) {
		cout << "Failed to open file1\n";
	}

	fopen_s(&f2, "file2.txt", "w");
	if (!f2) {
		cout << "Failed to open file2\n";
	}
}

char* readStringFromFile(FILE* file) {
	char* str = (char*)calloc(6, sizeof(char));
	if (!str) {
		printf("Memory allocation error :(\n");
		return NULL;
	}

	int capacity = 5;
	int length = 0;
	char c;
	const int CHUNK = 5;

	while ((c = fgetc(file)) != '\n' && c != '.') {
		if (length >= capacity) {
			capacity += CHUNK;
			char* temp = (char*)realloc(str, capacity + 1);
			if (!temp) {
				printf("Memory allocation error :(\n");
				free(str);
				return NULL;
			}
			str = temp;
		}

		str[length] = c;
		length++;
	}

	str[length] = '\0';
	return str;
}

void fileProcess() {
	char str[100];
	fgets(str, sizeof(str), f1);
	fclose(f1);

	char key = 0;
	bool flag = false;
	int strLen = strlen(str);
	int i = 0;
	int r = 0;
fromstart:
	for (i; i < strLen - 1; i++)
	{
		if (str[i] == str[i + 1] && str[i] != '+' && str[i] != '-')
		{
			flag = true;
			key = str[i];
			if (i == 0 && r == 0)
			{
				r++;
				goto fromstart;
			}
			int j = i;
			while (str[j] == str[i])
			{
				j++;
			}
			while (str[j] != '\0')
			{
				str[i++] = str[j++];
			}
			str[i] = '\0';
			strLen = strlen(str);
			i = -1;

			for (int i = 0; i < strLen - 1; i++)
			{
				if (str[i] == key)
				{
					int j = i;
					for (j; j < strLen; j++)
					{
						str[j] = str[j + 1];
					}
				}
			}
		}
	}

	str[strLen] = '\0';

	if (flag == false)
	{
		str[strLen] = '*';
		str[strLen + 1] = '\0';
	}
	fputs(str, f2);
	fclose(f2);

}

//int main() {
//	files();
//	char* example = readStringFromFile(f1);
//	rewind(f1);
//	fileProcess();
//	return 0;
//}