/* Copyright (c) 2026 The ANTLR Project. All rights reserved.
 * Use of this file is governed by the BSD 3-clause license that
 * can be found in the LICENSE.txt file in the project root.
 */

#include <memory>
#include <string>
#include <vector>

#include "ANTLRInputStream.h"
#include "Token.h"
#include "tree/xpath/XPathLexer.h"

#include "gtest/gtest.h"

namespace antlr4 {
namespace {

  // XPathLexer is a generated lexer that ships with the runtime.
  void ExpectXPathTokens(Lexer &lexer) {
    const std::vector<std::unique_ptr<Token>> tokens = lexer.getAllTokens();
    ASSERT_EQ(tokens.size(), 4u);
    EXPECT_EQ(tokens[0]->getType(), XPathLexer::ANYWHERE);
    EXPECT_EQ(tokens[1]->getText(), "expr");
    EXPECT_EQ(tokens[1]->getType(), XPathLexer::RULE_REF);
    EXPECT_EQ(tokens[2]->getType(), XPathLexer::ROOT);
    EXPECT_EQ(tokens[3]->getText(), "ID");
    EXPECT_EQ(tokens[3]->getType(), XPathLexer::TOKEN_REF);
  }

  TEST(LexerTest, SetInputStreamOnLexerWithoutInput) {
    XPathLexer lexer(nullptr);
    ANTLRInputStream input("//expr/ID");
    lexer.setInputStream(&input);
    ExpectXPathTokens(lexer);
  }

  // The previous stream is only borrowed and may be gone when the lexer is
  // given the next one.
  TEST(LexerTest, SetInputStreamAfterPreviousStreamIsDestroyed) {
    auto first = std::make_unique<ANTLRInputStream>("//a/b");
    XPathLexer lexer(first.get());
    EXPECT_EQ(lexer.getAllTokens().size(), 4u);
    first.reset();

    ANTLRInputStream second("//expr/ID");
    lexer.setInputStream(&second);
    ExpectXPathTokens(lexer);
  }

}  // namespace
}  // namespace antlr4
