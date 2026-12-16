#include "token_reader.h"

#include <iomanip>
#include <stdexcept>

TokenReader::TokenReader(std::istream& stream) : stream_(stream) {
}

void TokenReader::Expect(const std::string& expected) {
	const std::string word = ReadWord();
	if (word != expected) {
		Fail("'" + expected + "' expected, found '" + word + "'");
	}
}

int TokenReader::ReadInt(int minimum, int maximum) {
	long long value = 0;
	if (!(stream_ >> value)) {
		Fail("a number expected");
	}
	if (value < minimum || value > maximum) {
		Fail("number " + std::to_string(value) + " is out of range");
	}
	return static_cast<int>(value);
}

unsigned int TokenReader::ReadUnsigned() {
	long long value = 0;
	if (!(stream_ >> value) || value < 0 || value > 4294967295LL) {
		Fail("an unsigned number expected");
	}
	return static_cast<unsigned int>(value);
}

bool TokenReader::ReadFlag() {
	return ReadInt(0, 1) == 1;
}

std::string TokenReader::ReadWord() {
	std::string word;
	if (!(stream_ >> word)) {
		Fail("unexpected end of file");
	}
	return word;
}

std::string TokenReader::ReadQuoted() {
	std::string text;
	if (!(stream_ >> std::quoted(text))) {
		Fail("a quoted text expected");
	}
	return text;
}

void TokenReader::Fail(const std::string& what) const {
	throw std::runtime_error(what);
}
