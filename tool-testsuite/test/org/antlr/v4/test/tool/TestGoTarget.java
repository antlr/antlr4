/*
 * Copyright (c) 2012-2017 The ANTLR Project. All rights reserved.
 * Use of this file is governed by the BSD 3-clause license that
 * can be found in the LICENSE.txt file in the project root.
 */

package org.antlr.v4.test.tool;

import org.antlr.v4.codegen.target.GoTarget;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

import java.io.File;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;

public class TestGoTarget {
	private static final String EXECUTABLE = "gofmt";

	@Test public void testLocateOnPathWithoutPath() {
		assertNull(GoTarget.locateOnPath(null, EXECUTABLE));
		assertNull(GoTarget.locateOnPath("", EXECUTABLE));
	}

	/** A relative entry resolves against the working directory, so it is never used. */
	@Test public void testLocateOnPathSkipsRelativeEntries() throws IOException {
		Path workingDirectory = Paths.get("").toAbsolutePath();
		Path directory = Files.createTempDirectory(workingDirectory, "antlr-gofmt");
		Path executable = executableIn(directory);
		String relative = workingDirectory.relativize(directory).toString();
		try {
			assertNull(GoTarget.locateOnPath(".", EXECUTABLE));
			assertNull(GoTarget.locateOnPath(relative, EXECUTABLE));
			assertNull(GoTarget.locateOnPath("." + File.separator + relative, EXECUTABLE));

			// the same directory named absolutely is used, so the assertions above are not vacuous
			assertEquals(executable.toString(), GoTarget.locateOnPath(directory.toString(), EXECUTABLE));
		}
		finally {
			Files.delete(executable);
			Files.delete(directory);
		}
	}

	@Test public void testLocateOnPathPrefersAnAbsoluteEntry(@TempDir Path tempDir) throws IOException {
		Path executable = executableIn(tempDir);
		String path = "." + File.pathSeparator + tempDir;

		assertEquals(executable.toString(), GoTarget.locateOnPath(path, EXECUTABLE));
	}

	@Test public void testLocateOnPathAcceptsQuotedEntries(@TempDir Path tempDir) throws IOException {
		Path executable = executableIn(tempDir);

		assertEquals(executable.toString(), GoTarget.locateOnPath("\"" + tempDir + "\"", EXECUTABLE));
	}

	private static Path executableIn(Path directory) throws IOException {
		Path executable = Files.createFile(directory.resolve(EXECUTABLE));
		executable.toFile().setExecutable(true);
		return executable;
	}
}
