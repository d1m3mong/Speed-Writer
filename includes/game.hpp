#pragma once

#include "..\flags.hpp"

#include <SDL3/SDL.h>

#include <cctype>
#include <cstddef>
#include <iostream>
#include <random>
#include <string>
#include <vector>

static std::string words[]{
    "Name", "Banana", "Apple", "Age", "Pool", "Gnome",
};

namespace Game {
class Game {
  std::string str{};
  std::vector<std::string> m_words{};
  size_t cursor{};
  size_t currentWord{};

public:
  void generateRandomString(int amount = 10) {
    str.clear();
    m_words.clear();
    cursor = 0;
    currentWord = 0;

    std::random_device dv;
    std::mt19937 gen{dv()};
    std::uniform_int_distribution<int> dist(
        0, static_cast<int>(std::size(words)) - 1);

    size_t i = 1;

    while (i <= amount) {
      std::string &s = words[dist(gen)];

      str.append(s);
      str.append(" ");
      m_words.push_back(s);

      i++;
    }
  }

  bool validInput(SDL_Keycode key) {
    if (key > 0 && key < 128) {
      return std::isprint(static_cast<unsigned char>(key)) != 0;
    }

    return false;
  }

  bool correctInput(const char c) {
    if (isFinished())
      return false;

    if (getCurrentChar() != c)
      return false;

    cursor++;

#ifdef DEBUG
    std::cout << getCurrentChar() << "\n";
    std::cout << c << "\n";
#endif

    if (cursor == m_words[currentWord].length()) {
      cursor = 0;
      currentWord++;
    }

    return true;
  }

  bool isFinished() const { return currentWord >= m_words.size(); }

  const std::string &getCurrentWord() const {
    static const std::string empty{};

    if (isFinished())
      return empty;
    return m_words[currentWord];
  }

  const char getCurrentChar() const {
    if (isFinished())
      return '\0';
    return m_words[currentWord].at(cursor);
  }

  const std::string &getString() const { return str; }

  const float getLetterIndex() const { return cursor; }
};

inline SDL_Color evaluateColor(bool lastTimeWrong) {
  if (lastTimeWrong) {
    return {255, 0, 0, 255};
  }

  return {255, 255, 255, 255};
}

} // namespace Game
