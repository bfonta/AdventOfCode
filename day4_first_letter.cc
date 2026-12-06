#include <iostream>
#include <fstream>
#include <vector>
#include <cassert>
#include <set>
#include <vector>
#include <numeric>

bool is_compatible(char letter1, char letter2) {
  return letter1 == letter2 || letter1 == '?' || letter2 == '?';
}

bool matches(char letter, int pos, int dist, const std::vector<char>& line) {
  std::set<char> unique = {letter};
  int ielem = pos;

  while (ielem < line.size()) {
	unique.insert(line[ielem]);
	if ((unique.size() > 1 and !unique.contains('?')) or
		unique.size() > 2) { // a question mark was already matched to two different letters
	  return false;
	}
	  
	if ( !is_compatible(letter, line[ielem]) ) return false;
	ielem += dist;
  }
  return true;
}

int find_next(char letter, int initpos, const std::vector<char>& line) {
  for (int ipos=initpos+1; ipos<line.size(); ++ipos) {
	if ( is_compatible(letter, line[ipos]) ) return ipos;
  }
  return -1;
}

int compute_ninst(const std::vector<char>& line) {
  assert(line.size()>0);
  char first_letter = line[0];
  int old_pos;
  int search_pos = 0;

  while (true) {
	search_pos = find_next(first_letter, search_pos, line);
	if (search_pos == -1) {
	  return line.size(); // if the first letter does not repeat, the instruction is the full sequence
	}
	if ( !matches(first_letter, search_pos, search_pos, line) ) {
	  continue;
	}
	/* at this point the first letter was matched over the full length of the sequence
	   we need to check that the remaining letters of the sequence also match
	   if not, go back to the start of the while loop, and
	   extend the original sequence until the next appearance of the first letter */
	bool mismatch = false;
	for (int ipos=1; ipos<search_pos; ++ipos) {
	  if ( !matches(line[ipos], ipos, search_pos, line) ) mismatch = true;
	}
	if (!mismatch) return search_pos; // all letters of the instruction are compatible with the rest of the sequence
  }
  
  return -1;
}

/* instead of brute-forcing, which is unsustainable for sequences with many question marks, just ensure compatibility of each letter
   starting from the first */
int main(int argc, char** argv)
{
  // read input grid / field
  std::ifstream file("input/day4_part2.txt"); 
  if (!file.is_open()) {
	std::cerr << "Error: Could not open the file!" << std::endl;
	return 1;
  }

  std::vector<int> all;
  char letter;
  int ninstr=0;
  std::vector<char> line;
  while (file.get(letter)) {
	if (letter != '\n') {
	  line.push_back(letter);
	  continue;
	}

	for (auto& ll: line) std::cout << ll;
	std::cout << ", " << compute_ninst(line) << std::endl;
	ninstr += compute_ninst(line);
	line.clear();
  }
  file.close();
	
  std::cout << std::endl;
  std::cout << ninstr << std::endl;
  return 0;
}
