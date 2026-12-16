#ifndef ROBOT_LAB_BOUNDED_VALUE_H_
#define ROBOT_LAB_BOUNDED_VALUE_H_

class BoundedValue {
public:
	explicit BoundedValue(int maximum);

	int current() const;
	int maximum() const;
	bool IsEmpty() const;
	bool IsFull() const;

	int Increase(int amount);
	int Decrease(int amount);

	void Fill();

	void SetMaximum(int maximum);

private:
	void ValidateAmount(int amount) const;
	void ValidateMaximum(int maximum) const;

	int current_;
	int maximum_;
};

#endif
