#ifndef ROBOT_LAB_EXPERIENCE_H_
#define ROBOT_LAB_EXPERIENCE_H_

class Experience {
public:
	Experience(int required_for_next_rank, int growth_percent);

	int current() const;
	int required_for_next_rank() const;

	int Add(int amount);

	void Restore(int current, int required_for_next_rank);

private:
	int current_;
	int required_for_next_rank_;
	int growth_percent_;
};

#endif
