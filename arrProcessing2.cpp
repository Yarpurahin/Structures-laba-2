#include <iostream>

using namespace std;

char* inputStringMalloc() {
    char* str = NULL;
    int size = 1;
    int i = 0;
    char c;

    printf("Enter the string: ");

    while ((c = getchar()) != '\n' && c != EOF) {
        char* temp = (char*)malloc(size + 1);
        if (!temp) {
            printf("Memory allocation error!\n");
            free(str);
            return 0;
        }

        if (str) {
            strcpy_s(temp, size, str);
            free(str);
        }

        temp[i] = c;
        temp[i + 1] = '\0';

        str = temp;
        i++;
        size++;
    }

    if (!str) {
        str = (char*)malloc(1);
        str[0] = '\0';
    }

    return str;
}

void arrProcess(char* arr) {
    int arrLen = strlen(arr);
    bool flag = false;
    char key = 0;
    int r = 0;
fromstart:
    for (int i = 0; i < arrLen - 1; i++) {
        if ((arr[i] == arr[i + 1]) && !isdigit(arr[i]) && arr[i] != '+' && arr[i] != '-')
        {
            flag = true;
            key = arr[i];
            if (i == 0 && r == 0) {
                r++;
                goto fromstart;
            }

            int j = i + 1;
            while (j < arrLen && arr[j] == key)
                j++;

            memmove(arr + i + 1, arr + j, arrLen - j + 1);

            arrLen = strlen(arr);
            i = -1;


            for (int i = 0; i < arrLen - 1; i++)
            {
                if (arr[i] == key)
                {
                    int j = i;
                    for (j; j < arrLen; j++)
                    {
                        arr[j] = arr[j + 1];
                    }
                }
            }
        }
    }
    if (arr[0] == key) arr[0] = '\n';

    if (!flag)
    {
        arr[arrLen] = '*';
        arr[arrLen + 1] = '\0';
    }

}

//int main() {
//    char* example = inputStringMalloc();
//    arrProcess(example);
//    cout << example;
//    return 1;
//}