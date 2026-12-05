#include <fstream>
#include <iostream>
#include <math.h>
#include <string>
#include <vector>

std::vector<std::string> read_file(std::string &filename) {
  std::vector<std::string> input;
  std::ifstream file(filename);
  std::string line;

  while (getline(file, line)) {
    input.push_back(line);
  }

  return input;
}

void print_vector(std::vector<int> &input) {
  for (int i = 0; i < input.size(); i++) {
    std::cout << "i: " << i << " val: " << input[i] << "\n";
  }
}

int count_squares(std::vector<int> &idxs, std::vector<std::string> &input,
                  int y) {
  int squares = 0;
  for (int i = 0; i < idxs.size(); i++) {
    int x = idxs[i];
    for (int k = i + 1; k < idxs.size(); k++) {
      int dist = abs(x - idxs[k]);
      int target_row = y + dist;

      if (target_row >= input.size()) {
        continue;
      }

      // std::cout << "y: " << y << " x: " << x << " dist: " << dist
      //           << " target row: " << target_row << "\n";

      if (input[y][x] == '#' && input[y][x + dist] == '#' &&
          input[target_row][x + dist] == '#' && input[target_row][x] == '#') {
        squares++;
        // std::cout << "SQUARE: " << " input[y][x] " << y << " " << x
        //           << " input[y][x+dist] " << y << " " << x + dist
        //           << " input[target_row][x+dist] " << target_row << " "
        //           << x + dist << " input[target_row][x] " << target_row << "
        //           "
        //           << x << " test " << input[target_row][x] << "\n ";
      }
    }
    // std::cout << "\n";
  }
  return squares;
}

int iterate_over_grid(std::vector<std::string> &input) {
  int ret = 0;
  std::vector<int> idxs = {};

  for (int y = 0; y < input.size(); y++) {
    for (int x = 0; x < input[y].size(); x++) {
      char element = input[y][x];
      if (element == '#') {
        idxs.push_back(x);
        // std::cout << "y: " << y << " x: " << x << " value: " << input[y][x]
        //           << "\n";
      }
    }
    ret += count_squares(idxs, input, y);
    idxs = {};
  }
  return ret;
}

int task1(std::string &filename) {
  std::vector<std::string> input = read_file(filename);
  return iterate_over_grid(input);
}

int main(int argc, char *argv[]) {
  std::string filename = "input";

  if (argc > 1) {
    filename = argv[1];
  }

  std::cout << "task1: " << task1(filename) << "\n";
  return 0;
}