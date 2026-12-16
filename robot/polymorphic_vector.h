#ifndef ROBOT_LAB_POLYMORPHIC_VECTOR_H_
#define ROBOT_LAB_POLYMORPHIC_VECTOR_H_

#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class PolymorphicVector {
public:
	PolymorphicVector() = default;

	PolymorphicVector(const PolymorphicVector& other) {
		items_.reserve(other.items_.size());
		for (const std::unique_ptr<T>& item : other.items_) {
			items_.push_back(item->Clone());
		}
	}

	PolymorphicVector(PolymorphicVector&& other) noexcept = default;

	PolymorphicVector& operator=(PolymorphicVector other) noexcept {
		items_.swap(other.items_);
		return *this;
	}

	~PolymorphicVector() = default;

	int size() const {
		return static_cast<int>(items_.size());
	}

	bool IsEmpty() const {
		return items_.empty();
	}

	T& At(int index) {
		ValidateIndex(index);
		return *items_[index];
	}

	const T& At(int index) const {
		ValidateIndex(index);
		return *items_[index];
	}

	void Add(std::unique_ptr<T> item) {
		if (item == nullptr) {
			throw std::invalid_argument("Item must not be null");
		}
		items_.push_back(std::move(item));
	}

	std::unique_ptr<T> Release(int index) {
		ValidateIndex(index);
		std::unique_ptr<T> item = std::move(items_[index]);
		items_.erase(items_.begin() + index);
		return item;
	}

	void RemoveAt(int index) {
		Release(index);
	}

	template <typename Predicate>
	void RemoveIf(Predicate predicate) {
		std::vector<std::unique_ptr<T>> kept;
		for (std::unique_ptr<T>& item : items_) {
			if (!predicate(*item)) {
				kept.push_back(std::move(item));
			}
		}
		items_.swap(kept);
	}

private:
	void ValidateIndex(int index) const {
		if (index < 0 || index >= size()) {
			throw std::out_of_range("Index is outside the list");
		}
	}

	std::vector<std::unique_ptr<T>> items_;
};

#endif
