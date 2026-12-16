#ifndef ROBOT_LAB_TOKEN_READER_H_
#define ROBOT_LAB_TOKEN_READER_H_

#include <istream>
#include <string>

class TokenReader {
public:
	explicit TokenReader(std::istream& stream);

	void Expect(const std::string& expected);

	int ReadInt(int minimum, int maximum);
	unsigned int ReadUnsigned();
	bool ReadFlag();
	std::string ReadWord();
	std::string ReadQuoted();

private:
	void Fail(const std::string& what) const;

	std::istream& stream_;
};

#endif
