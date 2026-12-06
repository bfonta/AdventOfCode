#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>

enum class waypoint {r=0, o=1, y=2, g=3, b=4, v=5};

int hash(int idx1, int idx2) {
  const int stride = 6;
  return idx1 + stride*idx2;
}

int main(int argc, char** argv)
{
  std::ifstream file("input/day2.txt"); 
  if (!file.is_open()) {
	std::cerr << "Error: Could not open the file!" << std::endl;
	return 1;
  }

  std::vector<int> waypoints;
  char current_waypoint;
  while (file >> current_waypoint) {
	int wp_int = -1;
	if (current_waypoint == 'r') {
	  wp_int = static_cast<int>(waypoint::r);
	} else if (current_waypoint == 'o') {
	  wp_int = static_cast<int>(waypoint::o);
	} else if (current_waypoint == 'y') {
	  wp_int = static_cast<int>(waypoint::y);
	} else if (current_waypoint == 'g') {
	  wp_int = static_cast<int>(waypoint::g);
	} else if (current_waypoint == 'b') {
	  wp_int = static_cast<int>(waypoint::b);
	} else if (current_waypoint == 'v') {
	  wp_int = static_cast<int>(waypoint::v);
	} else {
	  std::cout << "Wrong waypoint." << std::endl;
	  std::exit(1);
	}
	waypoints.push_back(wp_int);
  }
  file.close();

  std::unordered_map<int, int> dist_calculator = {
	{0, 6}, // red-red hash(0,0)
	{1, 5}, // orange-red hash(1,0)
	{2, 4},
	{3, 3},
	{4, 2},
	{5, 1},
	{6, 1},
	{7, 6},
	{8, 5},
	{9, 4},
	{10, 3},
	{11, 2},
	{12, 2},
	{13, 1},
	{14, 6},
	{15, 5},
	{16, 4},
	{17, 3},
	{18, 3},
	{19, 2},
	{20, 1},
	{21, 6},
	{22, 5},
	{23, 4},
	{24, 4},
	{25, 3},
	{26, 2},
	{27, 1},
	{28, 6},
	{29, 5},
	{30, 5},
	{31, 4},
	{32, 3},
	{33, 2},
	{34, 1},
	{35, 6}
  };


  for (auto& wp: waypoints) {
	if(wp==0) wp=6;
  }
  std::ranges::sort(waypoints, std::ranges::greater());
  for (auto& wp: waypoints) {
	if(wp==6) wp=0;
  }

  int distance = 0;
  int old = static_cast<int>(waypoint::r); // starts at red
  for (auto& wp: waypoints) {
	distance += dist_calculator[hash(old, wp)];
	old = wp;
	// std::cout << dist_calculator[hash(old, wp)] << ", " << distance << std::endl;
  }

  std::cout << distance << std::endl;
  return 0;
}
