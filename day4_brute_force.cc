#include <iostream>
#include <fstream>
#include <vector>
#include <cassert>
#include <set>
#include <vector>
#include <array>
#include <algorithm>

int compute_min_ninst(const std::vector<char>& line) {
  int ninstr = 0, counter = 0;
  std::vector<char> seq;
  std::set<char> unique;
  for (auto letter = line.begin(); letter != line.end(); ++letter) {
	if (letter==line.begin()) { // first letter
	  seq.push_back(*letter);
	  unique.insert(*letter);
	  continue;
	}

	if (*letter == seq[counter]) {
	  int nextpos = letter - line.begin() + 1;
	  counter = nextpos % seq.size();
	  unique.insert(*letter);
	  continue;
	}
	else {
	  if (unique.contains(*letter)) { // optimization
		letter = line.begin() + seq.size(); // point to the position just after the current sequence
		seq.push_back(*letter);
	  }
	  else { // new unique letter!
		// push back all letters including the unique one
		for (auto l = line.begin()+seq.size(); l != letter + 1; ++l) { 
		  seq.push_back(*l);
		}
	  }
	  counter=0;
	}
  }

  return static_cast<int>(seq.size());
}

std::vector<std::vector<char>> get_all_lines(const std::vector<char>& line, int nqmarks) {
  std::array<char, 6> options = {{'r', 'o', 'y', 'g', 'b', 'v'}};
  std::vector<std::vector<char>> guesses;

  std::vector<int> opt_idxs(nqmarks, 0);
  while (true) {
	std::vector<char> tmp;

	// for(int i=0; i<opt_idxs.size(); ++i) {
	//   std::cout << opt_idxs[i];
	// }
	// std::cout << std::endl;
	
	// replace question marks by one of the permutations
	int j=0;
	for (auto letter = line.begin(); letter != line.end(); ++letter) {
	  if (*letter == '?') {
		tmp.push_back(options[opt_idxs[j]]);
		++j;
	  }
	  else {
		tmp.push_back(*letter);
	  }
	}
	guesses.push_back(tmp);

	// check if all permutations have been tried
	if (nqmarks > 0) {
	  bool go = false;
	  for (auto opt : opt_idxs) {
		if (opt != options.size()-1) go = true;
	  }
	  if (!go) break;
	}
	else break;

	int old_idx;
	if (nqmarks > 0) {
	  old_idx = opt_idxs[0];
	  opt_idxs[0] = (opt_idxs[0]+1)%options.size();
	  for(int i=1; i<opt_idxs.size(); ++i) {
		if (opt_idxs[i-1] == 0 and old_idx == options.size()-1) {
		  old_idx = opt_idxs[i];
		  opt_idxs[i] = (opt_idxs[i]+1)%options.size();
		}	
	  }
	}
  }
  
  return guesses;
}

int main(int argc, char** argv)
{
  // read input grid / field
  std::ifstream file("input/day4.txt"); 
  if (!file.is_open()) {
	std::cerr << "Error: Could not open the file!" << std::endl;
	return 1;
  }
  
  std::vector<char> line;
  std::vector<int> all;
  char letter;
  int ninstr = 0;
  int nlines = 0;
  while (file.get(letter)) {
	if (letter != '\n') {
	  line.push_back(letter);
	  continue;
	}

	int nqmarks=0;  
	for (auto letter = line.begin(); letter != line.end(); ++letter) {
	  if (*letter == '?') ++nqmarks;
	}

	if (nqmarks >= line.size()-1) { //optimization when at most one of the letters is known
	  ++ninstr;
	  line.clear();
	  continue;
	}
	
	all.clear();
	std::vector<std::vector<char>> guess_lines = get_all_lines(line, nqmarks);
	for (auto guess : guess_lines) {
	  // for(auto g : guess) std::cout << g;
	  // std::cout << std::endl;
	  all.push_back( compute_min_ninst(guess) );
	}
	ninstr += *std::ranges::min_element(all);
	// std::cout << *std::ranges::min_element(all) << ", " << ninstr << std::endl;
	line.clear();
  }
  file.close();

  std::cout << std::endl;
  std::cout << ninstr << std::endl;
  return 0;
}
