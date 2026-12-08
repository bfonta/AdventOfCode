#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <cassert>
#include <charconv> // std::to_chars

bool has(std::vector<char> button, char c) {
  return std::find(button.begin(), button.end(), c) != button.end();
}
  
int extract_number(int start, std::vector<char>& button) {
    if (button.size() < 4 || button[0] != '[' || button.back() != ']') {
	  std::cout << "Wrong input!" << std::endl;
	  return -1;
    }

    int value = 0;
    const char* begin = button.data() + start;
    const char* end = button.data() + button.size() - 1;

    auto [ptr, ec] = std::from_chars(begin, end, value);

    if (ec == std::errc{} && ptr == end) {
        return value;
    }
    return -1;
}

char extract_char(std::vector<char>& button) {
	char extracted = button[1];
    button.pop_back();
    return extracted; 
}

std::pair<int, int> extract_pair(const std::vector<char>& button) {
    // Minimum valid "{0->0]" has 6 characters
    if (button.size() < 6 || button[0] != '[' || button.back() != ']') {
        std::cout << "Wrong input!" << std::endl;
        return {-1, -1};
    }

    const char* cur = button.data() + 1; // Skip '['
    const char* end = button.data() + button.size() - 1; // Stop before ']'

    // 1. Parse A
    int a = 0;
    auto [ptr1, ec1] = std::from_chars(cur, end, a);
    if (ec1 != std::errc{}) {
        return {-1, -1};
    }

    // 2. Verify "->" delimiter right after A (need at least 3 chars left: '-', '>', and 1 digit)
    if (end - ptr1 < 3 || ptr1[0] != '-' || ptr1[1] != '>') {
        std::cout << "Wrong input!" << std::endl;
        return {-1, -1};
    }

    // 3. Parse B
    int b = 0;
    auto [ptr2, ec2] = std::from_chars(ptr1 + 2, end, b);
    if (ec2 == std::errc{} && ptr2 == end) {
        return {a, b};
    }

    return {-1, -1};
}

void append(char c, std::vector<char>& status) {
  if (status.size()==1 and status[0]=='0')
	status[0] = c;
  else
	status.push_back(c);
}

size_t count_chars(int val) {
  size_t len = (val <= 0) ? 1 : 0; // Account for '-' sign or a single '0'
  while (val != 0) {
    val /= 10;
    ++len;
  }
  return len;
}

void multiply(int n, std::vector<char>& status) {
  int result;
  std::from_chars(status.data(), status.data() + status.size(), result);
  result *= n;
  status.resize(count_chars(result));
  std::to_chars(status.data(), status.data() + status.size(), result);
}

void divide(int n, std::vector<char>& status) {
  int result;
  std::from_chars(status.data(), status.data() + status.size(), result);
  result /= n;
  std::to_chars(status.data(), status.data() + status.size(), result);
}

void repl(char c1, char c2, std::vector<char>& status) {
  std::replace(status.begin(), status.end(), c1, c2); 
}

void octal(std::vector<char>& status) {
  int num;
  std::from_chars(status.data(), status.data() + status.size(), num);
  std::to_chars(status.data(), status.data() + status.size(), num, 8);
}

void backspace(std::vector<char>& status) {
  if (status.size()==1)
	status[0] = '0';
  else
	status.pop_back();
}

int main(int argc, char** argv)
{
  // read input 
  std::ifstream file("input/day5_dummy.txt"); 
  if (!file.is_open()) {
	std::cerr << "Error: Could not open the file!" << std::endl;
	return 1;
  }

  std::vector<std::vector<char>> buttons;
  std::vector<char> button;

  char c;
  while (file.get(c)) {
	if (c != ' ' and c != '\n') {
	  button.push_back(c);
	  continue;
	}
	buttons.push_back(button);
	button.clear();
  }
  file.close();
  
  int nbuttons = buttons.size();
  std::set<int> numbers;
  int npresses = 3;
  for(int ipress=1; ipress<=npresses; ++ipress) { // AT MOST npresses
	int ncombinations = std::pow(nbuttons, ipress);
	std::vector<int> comb(ipress, 0);

	int old_idx;
	int icomb = 0;
	while (icomb < ncombinations) { // 9 * 9 * 9 = 729 for part1
	  // define the specific combination to test
	  old_idx = comb[0];
	  comb[0] = (comb[0]+1)%nbuttons;
	  for(int i=1; i<nbuttons; ++i) {
		if (comb[i-1] == 0 and old_idx == nbuttons-1) {
		  old_idx = comb[i];
		  comb[i] = (comb[i]+1)%nbuttons;
		}	
	  }
	  ++icomb;

	  for(int i=0; i<comb.size(); ++i) {
		std::cout << comb[i];
	  }
	  std::cout << std::endl;

	  // test the combination and store the result
	  assert( comb.size() == ipress );
	  std::vector<char> status = {'0'};
	  for(int item : comb) {
		std::vector<char> button = buttons[item];
		for(auto& b: button) std::cout << b;
		std::cout << std::endl;

		if (has(button, '*')) {
		  int n = extract_number(2, button);
		  multiply(n, status);
		}
		else if (has(button, '/')) {
		  int n = extract_number(2, button);
		  divide(n, status);
		}
		else if (has(button, '-')) {
		  auto [l, r] = extract_pair(button);
		  repl(l, r, status);
		}
		else if (has(button, 'o')) {
		  octal(status);
		}
		else if (has(button, 'b')) {
		  backspace(status);
		}
		else {
		  char c = extract_char(button);
		  append(c, status);
		}

		for(auto& s: status) std::cout << s;
		std::cout << std::endl;

	  }

	  int result;
	  std::from_chars(status.data(), status.data() + status.size(), result);
	  numbers.insert(result);
	  std::cout << result << std::endl;
	  std::cout << std::endl;

	  for (auto& item : comb) item == 0;
	}
  }
  for (auto& number: numbers) std::cout << number << " ";
  std::cout << std::endl;
  std::cout << std::reduce(numbers.begin(), numbers.end()) << std::endl;
  return 0;
}
