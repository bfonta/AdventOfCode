#include <iostream>
#include <fstream>
#include <vector>
#include <limits>
#include <unordered_map>

int main(int argc, char** argv)
{
  std::ifstream file("input/day1.txt"); 
  if (!file.is_open()) {
	std::cerr << "Error: Could not open the file!" << std::endl;
	return 1;
  }

  std::vector<int> ids;
  int current_number;
  while (file >> current_number) {
	ids.push_back(current_number);
  }
  file.close();

  std::unordered_map<int, int> m;
  for (auto id: ids) {
	if(m.contains(id)) ++m[id];
	else m[id]=1;
  }

  int val1=std::numeric_limits<int>::max()-2;
  int val2=std::numeric_limits<int>::max()-1;
  int val3=std::numeric_limits<int>::max();
  int id1=0, id2=0, id3=0;
  for (auto& [k, v]: m) {	
	if (v<=val1) {
	  val3 = val2;
	  id3 = id2;
	  val2 = val1;
	  id2 = id1;
	  val1 = v;
	  id1 = k;
	}
	else if (v<=val2) {
	  val3 = val2;
	  id3 = id2;
	  val2 = v;
	  id2 = k;
	}
	else if (v<=val3) {
	  val3 = v;
	  id3 = k;
	}
  }

  std::cout << val1 << ", " << val2 << ", " << val3 << std::endl;
  std::cout << id1 << ", " << id2 << ", " << id3 << std::endl;
  std::cout <<  id1*id2*id3 << std::endl;
  return 0;
}
