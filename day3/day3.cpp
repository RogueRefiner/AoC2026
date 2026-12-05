#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <math.h>
#include <string>
#include <utility>
#include <vector>

using Point = std::pair<int, int>;
using Square = std::array<Point, 4>;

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

std::string print_point(const Point &a) {
  return "Point: y: " + std::to_string(a.first) +
         " x: " + std::to_string(a.second) + "\n";
}

void print_square(const std::vector<Square> &square) {
  for (int i = 0; i < square.size(); i++) {
    std::cout << "Point 1: " + print_point(square[i][0]) +
                     "Point 2: " + print_point(square[i][1]) +
                     "Point 3: " + print_point(square[i][2]) +
                     "Point 4: " + print_point(square[i][3]) + "\n";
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

      if (input[y][x] == '#' && input[y][x + dist] == '#' &&
          input[target_row][x + dist] == '#' && input[target_row][x] == '#') {
        squares++;
      }
    }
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

std::vector<Point> get_all_points(std::vector<std::string> &input) {
  std::vector<Point> ret = {};
  for (int y = 0; y < input.size(); y++) {
    for (int x = 0; x < input.size(); x++) {
      char element = input[y][x];
      if (element == '#') {
        ret.push_back(Point(y, x));
      }
    }
  }
  return ret;
}

Point calculate_dist(Point &curr_point, Point &next_point) {
  return Point(abs(curr_point.first - next_point.first),
               abs(curr_point.second - next_point.second));
}

int check_rotated_square(Point &curr_point, Point dist,
                         std::vector<std::string> &input,
                         std::vector<Square> &squares) {
  Point first_point =
      Point(curr_point.first + dist.first, curr_point.second + dist.second);
  Point second_point =
      Point(first_point.first + dist.second, first_point.second - dist.first);
  Point third_point =
      Point(second_point.first - dist.first, second_point.second - dist.second);

  if ((curr_point.first < 0 || curr_point.first >= input.size()) ||
      (first_point.first < 0 || first_point.first >= input.size()) ||
      (second_point.first < 0 || second_point.first >= input.size()) ||
      (third_point.first < 0 || third_point.first >= input.size())) {
    return false;
  }

  if ((curr_point.second < 0 || curr_point.second >= input[0].size()) ||
      (first_point.second < 0 || first_point.second >= input[0].size()) ||
      (second_point.second < 0 || second_point.second >= input[0].size()) ||
      (third_point.second < 0 || third_point.second >= input[0].size())) {
    return false;
  }
  bool is_square = input[curr_point.first][curr_point.second] == '#' &&
                   input[first_point.first][first_point.second] == '#' &&
                   input[second_point.first][second_point.second] == '#' &&
                   input[third_point.first][third_point.second] == '#';
  if (is_square) {
    Square square = {curr_point, first_point, second_point, third_point};
    std::sort(square.begin(), square.end());
    squares.push_back(square);
  }

  return is_square;
}

int count_rotated_squares(std::vector<Point> &points,
                          std::vector<std::string> &input,
                          std::vector<Square> &squares) {
  int ret = 0;
  for (int i = 0; i < points.size() - 1; i++) {
    Point curr_point = points[i];
    for (int y = 0; y < points.size(); y++) {
      if (i == y) {
        continue;
      }

      Point next_point = points[y];
      Point dist = calculate_dist(curr_point, next_point);
      ret += check_rotated_square(curr_point, dist, input, squares);
    }
  }

  return ret;
}

void dedup(std::vector<Square> &squares) {
  std::sort(squares.begin(), squares.end());

  auto it = std::unique(squares.begin(), squares.end());
  squares.erase(it, squares.end());
}

int task2(std::string &filename) {
  std::vector<std::string> input = read_file(filename);
  std::vector<Point> all_points = get_all_points(input);
  std::vector<Square> squares = {};

  count_rotated_squares(all_points, input, squares);
  dedup(squares);

  return squares.size();
}

int main(int argc, char *argv[]) {
  std::string filename = "input";

  if (argc > 1) {
    filename = argv[1];
  }
  std::cout << "task1: " << task1(filename) << "\n";
  std::cout << "task2: " << task2(filename) << "\n";

  return 0;
}
