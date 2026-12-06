#include <iostream>
#include <fstream>
#include <vector>
#include <cassert>

int count_squares(const std::vector<std::vector<char>>& forest,
				 int icol, int irow, int iedge) {
  int counter = 0;
  for(int ivtx=0; ivtx<iedge; ++ivtx) { //positive rotation
	if (forest[irow][icol+ivtx] != '#') continue;
	else if (forest[irow+ivtx][icol+iedge] != '#') continue;
	else if (forest[irow+iedge-ivtx][icol] != '#') continue;
	else if (forest[irow+iedge][icol+iedge-ivtx] != '#') continue;
	counter++;
  }
  return counter;
}

int main(int argc, char** argv)
{
  // read input grid / field
  std::ifstream file("input/day3.txt"); 
  if (!file.is_open()) {
	std::cerr << "Error: Could not open the file!" << std::endl;
	return 1;
  }

  std::vector<std::vector<char>> forest;
  char spot;
  std::vector<char> row;
  while (file.get(spot)) {
	if (spot == '\n') {
	  forest.push_back(row);
	  row.clear();
	}
	else row.push_back(spot);
  }
  file.close();

  // compute number of squares
  int nsquares = 0;
  assert(forest.size()>0);
  int ncols = forest[0].size();
  int nrows = forest.size();
  for (int irow=0; irow<nrows-1; ++irow) {
	for (int icol=0; icol<ncols; ++icol) {
	  for (int iedge=1; iedge<ncols-icol; ++iedge) {
		if (irow+iedge >= nrows) continue; // outside low boundary
		// std::cout << irow << ", " << icol << ", " << iedge << ", " << is_square(forest, icol, irow, iedge) << std::endl;
		nsquares += count_squares(forest, icol, irow, iedge);
	  }
	}
  }

  std::cout << std::endl;
  std::cout << nsquares << std::endl;
  return 0;
}
