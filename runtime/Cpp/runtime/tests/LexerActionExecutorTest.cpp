/* Copyright (c) 2026 The ANTLR Project. All rights reserved.
 * Use of this file is governed by the BSD 3-clause license that
 * can be found in the LICENSE.txt file in the project root.
 */

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "ANTLRInputStream.h"
#include "Lexer.h"
#include "Vocabulary.h"
#include "atn/ATN.h"
#include "atn/LexerActionExecutor.h"
#include "atn/LexerCustomAction.h"

#include "gtest/gtest.h"

namespace antlr4::atn {
namespace {

  // LexerCustomAction::execute() dispatches through Recognizer::action(), so the
  // executor needs a lexer; this one only records where the stream was pointing.
  class RecordingLexer final : public Lexer {
  public:
    explicit RecordingLexer(CharStream *input) : Lexer(input) {}

    void action(RuleContext * /*localctx*/, size_t /*ruleIndex*/, size_t /*actionIndex*/) override {
      actionIndexes.push_back(getInputStream()->index());
    }

    const std::vector<std::string>& getRuleNames() const override { return _names; }
    const std::vector<std::string>& getChannelNames() const override { return _names; }
    const std::vector<std::string>& getModeNames() const override { return _names; }
    std::string getGrammarFileName() const override { return "RecordingLexer.g4"; }
    const dfa::Vocabulary& getVocabulary() const override { return _vocabulary; }
    const ATN& getATN() const override { return _atn; }

    std::vector<size_t> actionIndexes;

  private:
    const std::vector<std::string> _names;
    const dfa::Vocabulary _vocabulary;
    const ATN _atn;
  };

  Ref<const LexerActionExecutor> IndexedCustomAction(int offset) {
    return LexerActionExecutor::append(nullptr, std::make_shared<LexerCustomAction>(0, 0))
        ->fixOffsetBeforeMatch(offset);
  }

  // 'I : "a" { action } "b" ;' matching "ab": the action sits one character into
  // a two character token, so execute() has to put the stream back at the end of
  // the match. The lexer reads index() right after this to close the token and
  // to start the next one.
  TEST(LexerActionExecutorTest, RestoresStreamPositionAfterMidTokenAction) {
    ANTLRInputStream input("ab");
    RecordingLexer lexer(&input);
    const Ref<const LexerActionExecutor> executor = IndexedCustomAction(1);

    input.seek(2);  // the lexer seeks to the end of the match before acting
    executor->execute(&lexer, &input, 0);

    ASSERT_EQ(lexer.actionIndexes.size(), 1U);
    EXPECT_EQ(lexer.actionIndexes[0], 1U) << "action ran at the wrong offset";
    EXPECT_EQ(input.index(), 2U) << "stream left inside the matched token";
  }

  // An action at the end of the rule already leaves the stream where it belongs.
  TEST(LexerActionExecutorTest, KeepsStreamPositionAfterTrailingAction) {
    ANTLRInputStream input("ab");
    RecordingLexer lexer(&input);
    const Ref<const LexerActionExecutor> executor = IndexedCustomAction(2);

    input.seek(2);
    executor->execute(&lexer, &input, 0);

    ASSERT_EQ(lexer.actionIndexes.size(), 1U);
    EXPECT_EQ(lexer.actionIndexes[0], 2U);
    EXPECT_EQ(input.index(), 2U);
  }

}  // namespace
}  // namespace antlr4::atn
