#include <errno.h>
#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <unordered_map>

struct Jump {
	char from = '\0';
	char to = '\0';

	Jump() = default;
	bool operator==(const Jump& rhs) const {
		if (this->from == rhs.from && this->to == rhs.to) {
			return true;
		}
		return false;
	}
};

template<>
struct std::hash<Jump>
{
    std::size_t operator()(const Jump &j) const
    {
        return (std::hash<char>()(j.from) ^ (std::hash<char>()(j.to) << 1));
    }
};

char s_pattern[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
std::unordered_map<Jump, int> s_distanceByJump;
char* s_program;

void calcJumpDistances() {
	for (int i = 0; i < sizeof(s_pattern); i++) {
		for (int j = 0; j < sizeof(s_pattern); j++) {
			Jump jump;
			jump.from = s_pattern[i];
			jump.to = s_pattern[j];

			int distance = 0;
			bool found = false;
			// k can't be zero because we need to look for the NEXT occurence
			for (int k = 1; k < (sizeof(s_pattern) + 1); k++) {
				if (s_pattern[(i + k) % sizeof(s_pattern)] == jump.to) {
					found = true;
					distance = k;
				}
			}

			assert(found);
			s_distanceByJump[jump] = distance;

			// printf("From '%c' to '%c': %i\n", jump.from, jump.to, distance);
		}
	}
}

void part1() {
	// const char* s_program = "vvvvvv";
	const char* file = "D02.txt";
	FILE* fp = fopen(file, "r");

	if (!fp) {
		fprintf(stderr, "Failed ot open.\n");
		exit(EXIT_FAILURE);
	}
	if (fseek(fp, 0, SEEK_END) < 0) {
		fprintf(stderr, "Failed to seek to end.\n");
		exit(EXIT_FAILURE);
	}
	long fileSize = ftell(fp);
	if (fileSize < 0) {
		fprintf(stderr, "Failed to ftell.\n");
		exit(EXIT_FAILURE);
	}
	if (fseek(fp, 0, SEEK_SET) < 0) {
		fprintf(stderr, "Failed to seek to the beginning.\n");
		exit(EXIT_FAILURE);
	}
	void* buffer = malloc(fileSize + 1);
	if (!buffer) {
		fprintf(stderr, "Failed to malloc.\n");
		exit(EXIT_FAILURE);
	}
	size_t bytes =  fread(buffer, sizeof(char), fileSize, fp);
	if (bytes < fileSize) {
		fprintf(stderr, "Failed to read.\nRead %i/%iB.\n", bytes, fileSize);
		exit(EXIT_FAILURE);
	}
	s_program = (char*)buffer;
	s_program[fileSize] = '\0';

	int jumpCount = strlen(s_program);
	int totalDistance = 0;
	Jump jump;
	jump.from = s_pattern[0];
	jump.to = s_pattern[0];
	for (int i = 0; i < jumpCount; i++) {
		jump.from = jump.to;
		jump.to = s_program[i];

		totalDistance += s_distanceByJump[jump];
	}

	printf("Total distance = %i\n", totalDistance);

	fclose(fp);
}

void part2() {
	std::unordered_map<char,int> countByLetter;
	size_t programLength = strlen(s_program);
	for (int i = 0; i < programLength; i++) {
		countByLetter[s_program[i]]++;
	}

	int distance = 0;
	Jump jump;
	jump.to = 'r';
	for (int i = 0; i < programLength; i++) {
		jump.from = jump.to;

		int maxDistance = 0;
		char maxDistanceLetter;
		for (int j = 0; j < sizeof(s_pattern); j++) {
			if (countByLetter[s_pattern[j]] <= 0) {
				continue;
			}
			jump.to = s_pattern[j];
			int testDistance = s_distanceByJump[jump];
			if (testDistance > maxDistance) {
				maxDistance = testDistance;
				maxDistanceLetter = jump.to;
			}
		}
		jump.to = maxDistanceLetter;
		countByLetter[jump.to]--;
		distance += maxDistance;
	}

	printf("Max distance = %i\n", distance);
}

int main() {
	calcJumpDistances();
	part1();
	part2();
	free(s_program);
}
