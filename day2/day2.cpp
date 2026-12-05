
#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>

std::string read_file(std::string &filename) {
  std::string input;
  std::ifstream file(filename);
  std::string line;

  while (getline(file, line)) {
    input += line;
  }

  return input;
}

int task1(std::string &filename, std::string &sequence) {
  std::string program = read_file(filename);

  int ret = 0;
  int curr_pos = 0;

  for (int i = 0; i < program.size(); i++) {
    char target = program[i];

    int next_pos = sequence.find(target);

    if (curr_pos == next_pos) {
      // std::cout << "curr_pos: " << curr_pos << " next_pos: " << next_pos
      //           << "\n";
      ret += 6;
    }

    if (curr_pos < next_pos) {
      // std::cout << "curr_pos: " << curr_pos << " next_pos: " << next_pos
      //           << "\n";
      ret += next_pos - curr_pos;
    }

    if (curr_pos > next_pos) {
      // std::cout << "wrap around - curr_pos: " << curr_pos << " next_pos: " <<
      // next_pos << "\n"; e.g. curr pos = 5, next_pos = 4
      ret += 6 - curr_pos + next_pos;
    }
    curr_pos = next_pos;
  }

  return ret;
}

int count_char(std::string str, char ch) {
  int count = 0;
  for (int i = 0; i < str.size(); i++) {
    if (str[i] == ch) {
      count++;
    }
  }
  return count;
}

void remove_char(std::string &program, char ch) {
  int found = program.find(ch);
  while (found >= 0) {
    program.erase(found, 1);
    found = program.find(ch);
  }
}

int calc_dist(int curr_pos, int next_pos) {
  int dist = 0;

  if (curr_pos < next_pos) {
    dist = next_pos - curr_pos;
    // std::cout << next_pos - curr_pos << " curr_pos < next_pos " << "\n";
  }

  if (curr_pos > next_pos) {
    dist = 6 - curr_pos + next_pos;
    // std::cout << 6 - curr_pos + next_pos << " curr_pos > next_pos" << "\n";
  }
  return dist;
}

int task2(std::string &filename, std::string &sequence) {
  int ret = 0;
  std::string program = read_file(filename);

  char target = *std::find_first_of(program.begin(), program.end(),
                                    sequence.begin(), sequence.end());
  int curr_idx = sequence.find(target);
  ret += 6 * count_char(program, target);
  remove_char(program, target);

  // std::cout << "ret 1: " << ret << " program: " << program
  //           << " target: " << target << "\n";

  int max_dist = 0;
  while (program.size() > 0) {
    for (int i = 0; i < sequence.size(); i++) {
      if (program.find(sequence[i]) != std::string::npos) {
        int dist = calc_dist(curr_idx, sequence.find(sequence[i]));
        if (dist > max_dist) {
          max_dist = dist;
          target = sequence[i];
        }
      }
    }
    curr_idx = sequence.find(target);

    ret += max_dist;
    ret += 6 * (count_char(program, target) - 1);
    remove_char(program, target);
    // std::cout << "ret 2: " << ret << " program: " << program
    //           << " target: " << target << "\n";

    max_dist = 0;
  }
  return ret;
}

int main() {
  std::string FILES[] = {"testinput", "input"};
  std::string sequence = "roygbv";

  std::cout << task1(FILES[1], sequence) << "\n";
  std::cout << task2(FILES[1], sequence) << "\n";

  return 0;
}
