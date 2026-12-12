/* Copyright (c) 2026 The ANTLR Project. All rights reserved.
 * Use of this file is governed by the BSD 3-clause license that
 * can be found in the LICENSE.txt file in the project root.
 */

#include <memory>
#include <string>
#include <vector>

#include "tree/pattern/Chunk.h"
#include "tree/pattern/ParseTreePatternMatcher.h"
#include "tree/pattern/TagChunk.h"
#include "tree/pattern/TextChunk.h"

#include "gtest/gtest.h"

namespace antlr4::tree::pattern {
namespace {

  // tokenize() tells a tag apart from raw text by the runtime type of each
  // element split() hands back, so the elements have to keep that type.
  TEST(ParseTreePatternMatcherTest, SplitKeepsChunkTypes) {
    ParseTreePatternMatcher matcher(nullptr, nullptr);

    std::vector<std::unique_ptr<Chunk>> chunks = matcher.split("<ID> = <e:expr>;");

    ASSERT_EQ(chunks.size(), 4u);

    auto *id = dynamic_cast<TagChunk *>(chunks[0].get());
    ASSERT_NE(id, nullptr) << chunks[0]->toString();
    EXPECT_EQ(id->getTag(), "ID");
    EXPECT_EQ(id->getLabel(), "");

    auto *between = dynamic_cast<TextChunk *>(chunks[1].get());
    ASSERT_NE(between, nullptr) << chunks[1]->toString();
    EXPECT_EQ(between->getText(), " = ");

    auto *expr = dynamic_cast<TagChunk *>(chunks[2].get());
    ASSERT_NE(expr, nullptr) << chunks[2]->toString();
    EXPECT_EQ(expr->getTag(), "expr");
    EXPECT_EQ(expr->getLabel(), "e");

    auto *semicolon = dynamic_cast<TextChunk *>(chunks[3].get());
    ASSERT_NE(semicolon, nullptr) << chunks[3]->toString();
    EXPECT_EQ(semicolon->getText(), ";");
  }

  // The unescaped text chunk replaces the one stored earlier in split().
  TEST(ParseTreePatternMatcherTest, SplitUnescapesTextChunks) {
    ParseTreePatternMatcher matcher(nullptr, nullptr);

    std::vector<std::unique_ptr<Chunk>> chunks = matcher.split("\\<x\\> <ID>");

    ASSERT_EQ(chunks.size(), 2u);

    auto *text = dynamic_cast<TextChunk *>(chunks[0].get());
    ASSERT_NE(text, nullptr) << chunks[0]->toString();
    EXPECT_EQ(text->getText(), "<x> ");

    auto *id = dynamic_cast<TagChunk *>(chunks[1].get());
    ASSERT_NE(id, nullptr) << chunks[1]->toString();
    EXPECT_EQ(id->getTag(), "ID");
  }

}  // namespace
}  // namespace antlr4::tree::pattern
