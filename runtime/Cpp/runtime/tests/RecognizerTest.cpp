/* Copyright (c) 2026 The ANTLR Project. All rights reserved.
 * Use of this file is governed by the BSD 3-clause license that
 * can be found in the LICENSE.txt file in the project root.
 */

#include <atomic>
#include <cstddef>
#include <memory>
#include <new>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "CommonToken.h"
#include "Recognizer.h"
#include "Token.h"
#include "TokenFactory.h"
#include "Vocabulary.h"
#include "atn/ATN.h"
#include "atn/ATNType.h"

#include "gtest/gtest.h"

namespace antlr4 {
namespace {

  // Long enough that the vocabulary owns the characters on the heap rather than
  // inside the std::string itself.
  constexpr const char *ALPHA = "ALPHA_TOKEN_NAME_TOO_LONG_FOR_A_SMALL_STRING";
  constexpr const char *BETA = "BETA_TOKEN_NAME_TOO_LONG_FOR_A_SMALL_STRING";

  class TestRecognizer final : public Recognizer {
  public:
    TestRecognizer(std::vector<std::string> symbolicNames, std::vector<std::string> ruleNames)
        : _ruleNames(std::move(ruleNames)), _vocabulary({}, symbolicNames),
          _atn(atn::ATNType::PARSER, symbolicNames.size()) {}

    std::vector<std::string> const& getRuleNames() const override { return _ruleNames; }
    dfa::Vocabulary const& getVocabulary() const override { return _vocabulary; }
    std::string getGrammarFileName() const override { return "Test.g4"; }
    const atn::ATN& getATN() const override { return _atn; }
    IntStream* getInputStream() override { return nullptr; }
    void setInputStream(IntStream *) override {}
    TokenFactory<CommonToken>* getTokenFactory() override { return nullptr; }

  private:
    std::vector<std::string> _ruleNames;
    dfa::Vocabulary _vocabulary;
    atn::ATN _atn;
  };

  TEST(RecognizerTest, TokenTypesComeFromThisRecognizersVocabulary) {
    alignas(TestRecognizer) unsigned char storage[sizeof(TestRecognizer)];

    auto *first = new (storage) TestRecognizer({"", ALPHA}, {"alpha"});
    EXPECT_EQ(first->getTokenType(ALPHA), 1u);
    first->~TestRecognizer();

    // Recognizers come and go, and this one lands where the previous one was.
    auto *second = new (storage) TestRecognizer({"", "", BETA}, {"beta"});
    EXPECT_EQ(second->getTokenType(BETA), 2u);
    EXPECT_EQ(second->getTokenType(ALPHA), Token::INVALID_TYPE);
    second->~TestRecognizer();
  }

  TEST(RecognizerTest, ConcurrentRecognizersSeeTheirOwnNames) {
    constexpr size_t THREAD_COUNT = 8;
    constexpr size_t ROUND_COUNT = 128;

    std::atomic<size_t> wrong(0);
    std::vector<std::thread> threads;
    threads.reserve(THREAD_COUNT);
    for (size_t t = 0; t < THREAD_COUNT; t++) {
      threads.emplace_back([t, &wrong] {
        for (size_t r = 0; r < ROUND_COUNT; r++) {
          const std::string suffix = std::to_string(t) + "_" + std::to_string(r);
          const std::string tokenName = "TOKEN_" + suffix;
          const std::string ruleName = "rule_" + suffix;
          TestRecognizer recognizer({"", tokenName}, {ruleName});
          if (recognizer.getTokenType(tokenName) != 1) {
            wrong++;
          }
          if (recognizer.getRuleIndexMap().count(ruleName) != 1) {
            wrong++;
          }
        }
      });
    }
    for (auto &thread : threads) {
      thread.join();
    }

    EXPECT_EQ(wrong.load(), 0u);
  }

}  // namespace
}  // namespace antlr4
