#ifndef ROBOT_LAB_RGB_COLOR_H_
#define ROBOT_LAB_RGB_COLOR_H_

class RgbColor {
public:
	static constexpr int kMaxComponent = 255;

	RgbColor(int red, int green, int blue);

	int red() const;
	int green() const;
	int blue() const;

private:
	int Checked(int component) const;

	int red_;
	int green_;
	int blue_;
};

#endif
