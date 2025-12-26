#include "Functions.h"

char* getStrExactName(const char* msg) {
	char* str;
	char temp[MAX_STR_LENGTH];
	if (msg)
		printf("%s", msg);
	myGets(temp, MAX_STR_LENGTH, stdin);

	str = getDynStr(temp);
	return str;
}

char* getDynStr(char* str) {
	char* theStr;
	theStr = (char*)malloc((strlen(str) + 1) * sizeof(char));
	if (!theStr)
		return NULL;

	strcpy(theStr, str);
	return theStr;
}

//char* myGets(char* buffer, int size, FILE* source) {
//	char* ok;
//	if (buffer != NULL && size > 0)
//	{
//		do {
//			ok = fgets(buffer, size, source);
//		} while (ok && ((strlen(buffer) <= 1) && (isspace(buffer[0]))));
//		if (ok)
//		{
//			char* back = buffer + strlen(buffer);
//			//trim end spaces
//			while ((buffer < back) && (isspace(*--back)));
//			*(back + 1) = '\0';
//			return buffer;
//		}
//		buffer[0] = '\0';
//	}
//	return NULL;
//}

char* myGets(char* buffer, int size, FILE* source) {
	if (buffer != NULL && size > 0) {
		if (fgets(buffer, size, source)) {
			buffer[strcspn(buffer, "\n")] = '\0';
			return buffer;
		}
		*buffer = '\0';
	}
	return NULL;
}


char** splitCharsToWords(char* str, int* pCount, int* pTotalLength) {
	char temp[255];
	char* delimiters = " ";
	char* word;
	int count = 0;

	strcpy(temp, str);
	char** wordsArray = NULL;
	*pTotalLength = 0;

	word = strtok(temp, delimiters);
	while (word != NULL)
	{
		wordsArray = (char**)realloc(wordsArray, (count + 1) * sizeof(char*));
		if (!wordsArray) {
			for (int i = 0; i < count; i++) {
				free(wordsArray[i]);
			}
			free(wordsArray);
			return NULL;
		}

		wordsArray[count] = getDynStr(word);
		count++;
		*pTotalLength += (int)strlen(word);
		word = strtok(NULL, delimiters);
	}
	*pCount = count;
	return wordsArray;
}

void generalArrayFunction(void* arr, int size, int typeSize, void(*func)(void* element)){
	for (int i = 0; i < size; i++)
		func((char*)(arr)+i * typeSize);

}

int generalMergeArrays(void** dstArr, int* dstSize, const void* arr1, int arr1Size, const void* arr2, int arr2Size, int elementSize) {
	if (!dstArr || !dstSize || (!arr1 && arr1Size > 0) || (!arr2 && arr2Size > 0) || elementSize <= 0) {
		return 0;
	}

	void* newArray = malloc((arr1Size + arr2Size) * elementSize);
	if (!newArray) return 0;

	if (arr1 && arr1Size > 0) {
		memcpy(newArray, arr1, arr1Size * elementSize);
	}

	if (arr2 && arr2Size > 0) {
		memcpy((char*)newArray + (arr1Size * elementSize), arr2, arr2Size * elementSize);
	}

	*dstArr = newArray;
	*dstSize = arr1Size + arr2Size;
	return 1;
}

int getIntFromUser(int* val, char* message) {
	int ok;

	do {
		printf("%s ", message);
		scanf(" %d", val);
		getchar();

		ok = *val > 0;

		if (!ok) {
			printf("Error: Invalid integer, Try again...\n");
		}
	} while (!ok);

	return 1;
}

int getDoubleFromUser(double* val, char* message) {
	int ok;

	do {
		printf("%s ", message);
		scanf("%lf", val);
		getchar();

		ok = *val > 0;

		if (!ok) {
			printf("Error: Invalid double, Try again...\n");
		}
	} while (!ok);

	return 1;
}

void printIndentation(int count) {
	for (int i = 0; i < count; i++) {
		printf("\t");
	}
}
