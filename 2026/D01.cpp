#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <unordered_map>

#define LINESIZE 1000
#define EXTREME_COUNT 3

std::unordered_map<int, int> part1() {
	std::unordered_map<int, int> countById;

	// const char* file = "D01-test.txt";
	const char* file = "D01.txt";

	FILE* fp = fopen(file, "r");	
	if (!fp) {
		fprintf(stderr, "Failed to open file: %s\n", file);
		return countById;
	}

	char line[LINESIZE];
	while (fgets(line, LINESIZE, fp)) {
		int id = atoi(line);
		countById[id]++;
	}

	// element 0 is smallest, element 2 is largest
	int largest[EXTREME_COUNT];
	for (int i = 0; i < EXTREME_COUNT; i++) {
		largest[i] = INT_MIN;
	}

	for (auto ele : countById) {
		// printf("%i: %i\n", ele.first, ele.second);
		int pos = -1;
		for (int i = 0; i < EXTREME_COUNT; i++) {

			if (largest[i] == INT_MIN || ele.second >= countById[largest[i]]) {
				pos = i;
			}
		}

		if (pos < 0) { continue; }

		// insert at pos
		for (int i = 0; i < pos; i++) {
			largest[i] = largest[i + 1];
		}
		largest[pos] = ele.first;
	}

	int prod = largest[0];
	// printf("largest[%i] = %i\n", 0, largest[0]);
	for (int i = 1; i < EXTREME_COUNT; i++) {
		prod *= largest[i];
		// printf("largest[%i] = %i\n", i, largest[i]);
	}

	printf("Product of %i largest = %i\n", EXTREME_COUNT, prod);

	return countById;
}

void part2(std::unordered_map<int, int> countById) {
	int smallest[EXTREME_COUNT];
	for (int i = 0; i < EXTREME_COUNT; i++) {
		smallest[i] = INT_MAX;
	}

	for (auto ele : countById) {
		// printf("%i: %i\n", ele.first, ele.second);
		int pos = -1;
		for (int i = 0; i < EXTREME_COUNT; i++) {
			if (smallest[i] == INT_MAX || ele.second < countById[smallest[i]]) {
				pos = i;
			}
		}

		if (pos < 0) { continue; }

		// insert at pos
		for (int i = 0; i < pos; i++) {
			smallest[i] = smallest[i + 1];
		}
		smallest[pos] = ele.first;
	}

	// printf("smallest[%i] = %i\n", 0, smallest[0]);
	int prod = smallest[0];
	for (int i = 1; i < EXTREME_COUNT; i++) {
		prod *= smallest[i];
		// printf("smallest[%i] = %i\n", i, smallest[i]);
	}

	printf("Product of %i smallest = %i\n", EXTREME_COUNT, prod);
}

int main() {
	std::unordered_map<int, int> countById =  part1();
	part2(countById);
}
