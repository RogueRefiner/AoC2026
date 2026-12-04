// g++ day1.cpp -o day1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

//   for (const std::pair<const int, int> &pair_elem : freq) {
//     std::cout << pair_elem.first << " " << pair_elem.second << "\n";
//   }

void print(std::vector<int> &arr) {
  for (int i = 0; i < arr.size(); i++) {
    std::cout << arr[i] << "\n";
  }
}

std::vector<int> read_file(std::string &filename) {
  std::vector<int> input;
  std::ifstream file(filename);
  std::string line;

  while (getline(file, line)) {
    input.push_back(std::stoi(line));
  }

  return input;
}

void build_freq_map(std::unordered_map<int, int> &freq, std::vector<int> &arr) {
  for (int x : arr) {
    freq[x]++;
  }
}

void sort_vec(std::unordered_map<int, int> &freq, std::vector<int> &res) {
  std::vector<std::pair<int, int>> vec(freq.begin(), freq.end());

  std::sort(vec.begin(), vec.end(),
            [](auto &a, auto &b) { return a.second > b.second; });

  for (std::pair<int, int> &p : vec) {
    for (int i = 0; i < p.second; i++) {
      res.push_back(p.first);
    }
  }
}

void dedup(std::vector<int> &res) {
  std::vector<int>::iterator it = unique(res.begin(), res.end());
  res.erase(it, res.end());
}

int product_of_first_or_last_N(const std::vector<int> &arr, int n,
                               bool fromStart) {
  int result = 1;

  for (int i = 0; i < n; ++i) {
    int index = fromStart ? i : arr.size() - n + i;
    result *= arr[index];
  }

  return result;
}

int task1(std::string &filename) {
  std::vector<int> input = read_file(filename);
  std::vector<int> res;
  std::unordered_map<int, int> freq;

  build_freq_map(freq, input);
  sort_vec(freq, res);
  dedup(res);

  return product_of_first_or_last_N(res, 3, true);
}

int task2(std::string &filename) {
  std::vector<int> input = read_file(filename);
  std::vector<int> res;
  std::unordered_map<int, int> freq;

  build_freq_map(freq, input);
  sort_vec(freq, res);
  dedup(res);
  return product_of_first_or_last_N(res, 3, false);
}

int main() {
  std::string FILES[] = {"testinput", "input"};
  std::cout << task1(FILES[1]) << "\n";
  std::cout << task2(FILES[1]) << "\n";
  return 0;
}
