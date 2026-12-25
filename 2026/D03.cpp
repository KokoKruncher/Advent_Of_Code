#include <array>
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unordered_set>
#include <vector>

#define BUFSIZE 1000

class Coord {
public:
	uint32_t row = 0;
	uint32_t col = 0;

	Coord() = default;
	Coord(uint32_t _row, uint32_t _col) : row(_row), col(_col) {};

	bool operator==(const Coord& rhs) const {
		return(this->row == rhs.row && this->col == rhs.col);
	}
};

class TreeGrid {
public:
	uint32_t m_width;
	uint32_t m_height;
	std::vector<bool> m_isTree;

	TreeGrid() = delete;
	TreeGrid(uint32_t width, uint32_t height) {
		m_width = width;
		m_height = height;
		m_isTree.resize(width * height);
		for (int i = 0; i < (width * height); i++) {
			m_isTree[i] = false;
		}
	}

	bool isTree(Coord coord) {
		uint32_t index = coord.row + (m_height * coord.col);
		assert(index <= (m_width * m_height));
		return (m_isTree[index]);
	}

	void addTree(Coord coord) {
		uint32_t index = coord.row + (m_height * coord.col);
		assert(index <= (m_width * m_height));
		m_isTree[index] = true;
	}

	std::vector<Coord> getTreeCoords() {
		std::vector<Coord> coords;
		for (int i = 0; i < m_height; i++) {
			for (int j = 0; j < m_width; j++) {
				uint32_t index = i + (m_height * j);
				if (!m_isTree[index]) {
					continue;
				}
				coords.emplace_back(i, j);
			}
		}
		return coords;
	}
};

class Diagonal {
public:
	std::array<Coord, 2> m_corners;

	Diagonal(Coord coord1, Coord coord2) {
		m_corners[0] = coord1;
		m_corners[1] = coord2;
	}

	Diagonal flipped() {
		return Diagonal{m_corners[1], m_corners[0]};
	}

	bool operator==(const Diagonal& rhs) const {
		return ( this->m_corners[0] == rhs.m_corners[0] && this->m_corners[1] == rhs.m_corners[1]);
	}

	bool isVerticalOrHorizontal() {
		return (m_corners[0].row == m_corners[1].row || m_corners[0].col == m_corners[1].col);
	}

	uint32_t height() {
		return fabs((int)m_corners[0].row - (int)m_corners[1].row);
	}

	uint32_t width() {
		return fabs((int)m_corners[0].col - (int)m_corners[1].col);
	}
};


template<>
struct std::hash<Diagonal>
{
    std::size_t operator()(const Diagonal &d) const
    {
	    // i have no clue what im doing
	    size_t h = std::hash<uint32_t>()(d.m_corners[0].row);
	    h ^ (std::hash<uint32_t>()(d.m_corners[0].col) << 1); h << 1;
	    h ^ (std::hash<uint32_t>()(d.m_corners[1].row) << 1); h << 1;
	    h ^ (std::hash<uint32_t>()(d.m_corners[1].col) << 1); h << 1;
	    return h;
    }
};

void part1() {
	const char* file = "D03.txt";
	FILE* fp = fopen(file, "r");
	if (!fp) {
		exit(1);
	}
	char line[BUFSIZE];
	int rows = 0;
	int cols = 0;
	std::vector<Coord> treeCoords;
	while(fgets(line, BUFSIZE, fp)) {
		size_t len = strlen(line);

		rows++;
		if (len > cols) {
			cols = len;
		}

		for (int i = 0; i < len; i++) {
			if (line[i] != '#') {
				continue;
			}
			treeCoords.emplace_back(rows - 1, i);
		}
	}

	TreeGrid treeGrid{(uint32_t)cols, (uint32_t)rows};
	for (auto coord : treeCoords) {
		treeGrid.addTree(coord);
	}

	std::unordered_set<Diagonal> squareDiagonals;

	// row-based
	treeCoords = treeGrid.getTreeCoords();

	int squareCount = 0;
	for (int i = 0; i < treeCoords.size(); i++) {
		for (int j = i + 1; j < treeCoords.size(); j++) {
			Diagonal diag{treeCoords[i], treeCoords[j]};
			if (diag.isVerticalOrHorizontal()) {
				continue;
			}

			if (diag.height() != diag.width()) {
				continue;
			}

			if (squareDiagonals.count(diag) > 0) {
				continue;
			}

			Coord otherDiagCoord1{treeCoords[i].row, treeCoords[j].col};
			Coord otherDiagCoord2{treeCoords[j].row, treeCoords[i].col};
			if (!treeGrid.isTree(otherDiagCoord1) || !treeGrid.isTree(otherDiagCoord2)) {
				continue;
			}
			Diagonal otherDiag{otherDiagCoord1, otherDiagCoord2};
			squareDiagonals.insert(diag);
			squareDiagonals.insert(diag.flipped());
			squareDiagonals.insert(otherDiag);
			squareDiagonals.insert(otherDiag.flipped());

			squareCount++;
		}
	}

	printf("Square count: %i\n", squareCount);
}

int main() {
	part1();
	return 0;
}
