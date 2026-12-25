/*
 * Copyright (c) 2012-2017 The ANTLR Project. All rights reserved.
 * Use of this file is governed by the BSD 3-clause license that
 * can be found in the LICENSE.txt file in the project root.
 */

package org.antlr.v4.test.tool;

import org.antlr.v4.codegen.CodeGenerator;
import org.antlr.v4.codegen.Target;
import org.antlr.v4.codegen.UnicodeEscapes;
import org.antlr.v4.tool.Grammar;
import org.junit.jupiter.api.Test;

import static org.junit.jupiter.api.Assertions.assertEquals;

public class TestUnicodeEscapes {
	@Test
	public void latinJavaEscape() {
		checkUnicodeEscape("\\u0061", 0x0061, "Java");
	}

	@Test
	public void latinPythonEscape() {
		checkUnicodeEscape("\\u0061", 0x0061, "Python3");
	}

	@Test
	public void latinSwiftEscape() {
		checkUnicodeEscape("\\u{0061}", 0x0061, "Swift");
	}

	@Test
	public void bmpJavaEscape() {
		checkUnicodeEscape("\\uABCD", 0xABCD, "Java");
	}

	@Test
	public void bmpPythonEscape() {
		checkUnicodeEscape("\\uABCD", 0xABCD, "Python3");
	}

	@Test
	public void bmpSwiftEscape() {
		checkUnicodeEscape("\\u{ABCD}", 0xABCD, "Swift");
	}

	@Test
	public void smpJavaEscape() {
		checkUnicodeEscape("\\uD83D\\uDCA9", 0x1F4A9, "Java");
	}

	@Test
	public void smpPythonEscape() {
		checkUnicodeEscape("\\U0001F4A9", 0x1F4A9, "Python3");
	}

	@Test
	public void smpSwiftEscape() {
		checkUnicodeEscape("\\u{1F4A9}", 0x1F4A9, "Swift");
	}

	@Test
	public void javaStringLiteralEscapesTheCodePoint() throws Exception {
		checkJavaStringLiteral("\"a\\u00C0b\"", "a\u00C0b");
	}

	/** An offset escaped in place of the code point can be 0x0A or 0x22, and
	 *  javac decodes \\u000A and \\u0022 before it lexes, so the generated
	 *  string literal ends early.
	 */
	@Test
	public void javaStringLiteralEscapeDoesNotDependOnOffset() throws Exception {
		checkJavaStringLiteral("\"" + "a".repeat(10) + "\\u00C0\"", "a".repeat(10) + "\u00C0");
		checkJavaStringLiteral("\"" + "a".repeat(34) + "\\u00C0\"", "a".repeat(34) + "\u00C0");
	}

	private void checkJavaStringLiteral(String expected, String input) throws Exception {
		Grammar g = new Grammar("grammar T;\na : 'x' ;\n");
		Target target = CodeGenerator.create(g).getTarget();
		assertEquals(expected, target.getTargetStringLiteralFromString(input));
	}

	private void checkUnicodeEscape(String expected, int input, String language) {
		assertEquals(expected, UnicodeEscapes.escapeCodePoint(input, language));
	}
}
