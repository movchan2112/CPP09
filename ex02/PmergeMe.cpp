// Algorithm taken from new.cpp (Ford-Johnson / merge-insert sort, C++98)

#include "PmergeMe.hpp"
#include <iostream>
#include <stdexcept>
#include <climits>
#include <cstdlib>
#include <ctime>

// ---------- parsing ----------

static bool isDigits(const std::string& s) {
	if (s.empty()) return false;
	for (size_t i = 0; i < s.size(); ++i) {
		if (s[i] < '0' || s[i] > '9') return false;
	}
	return true;
}

static int parsePositiveInt(const std::string& s) {
	if (!isDigits(s)) throw std::runtime_error("Error");
	long v = std::strtol(s.c_str(), 0, 10);
	if (v <= 0 || v > INT_MAX) throw std::runtime_error("Error");
	return static_cast<int>(v);
}

// ---------- core data ----------

struct element {
	int num;
	int pos;
};

struct node {
	struct element* small;
	struct element* big;
};

// ---------- algorithm helpers ----------

static std::vector<int> buildJacobsthalOrder(int m) {
	std::vector<int> order;
	if (m == 0) return order;

	int j_prev = 1, j_curr = 1;
	int prev_bound = -1;

	while (prev_bound < m - 1) {
		int curr_bound = j_curr - 1;
		if (curr_bound >= m) curr_bound = m - 1;
		for (int i = curr_bound; i > prev_bound; i--)
			order.push_back(i);
		prev_bound = curr_bound;
		int j_next = j_curr + 2 * j_prev;
		j_prev = j_curr;
		j_curr = j_next;
	}
	return order;
}

static int binaryInsertIntoPrefix(std::vector<int>& mainChain,
								   std::vector<int>::iterator endIt,
								   int value,
								   int& comp)
{
	std::vector<int>::iterator lo = mainChain.begin();
	std::vector<int>::iterator hi = endIt;

	while (lo < hi) {
		std::vector<int>::iterator mid = lo + (hi - lo) / 2;
		++comp;
		if (*mid < value) lo = mid + 1;
		else              hi = mid;
	}
	int res = lo - mainChain.begin();
	mainChain.insert(lo, value);
	return res;
}

static std::vector<int> sortAll(std::vector<node>& info, int& comp) {
	std::vector<int> res;
	if (info.size() == 1) {
		if (info[0].small) {
			res.push_back(info[0].small->num);
			info[0].small->pos = 0;
			res.push_back(info[0].big->num);
			info[0].big->pos = 1;
		} else {
			res.push_back(info[0].big->num);
			info[0].big->pos = 0;
		}
		return res;
	}

	bool hasStraggler = (info.size() % 2) != 0;
	int  len          = (int)info.size();
	if (hasStraggler) len--;

	std::vector<node> pairs;
	for (int i = 0; i + 1 < len; i += 2) {
		node p;
		comp++;
		if (info[i].big->num <= info[i + 1].big->num) {
			p.small = info[i].big;
			p.big   = info[i + 1].big;
		} else {
			p.small = info[i + 1].big;
			p.big   = info[i].big;
		}
		pairs.push_back(p);
	}
	res = sortAll(pairs, comp);

	if (hasStraggler) {
		int iPos = binaryInsertIntoPrefix(res, res.end(), info[len].big->num, comp);
		info[len].big->pos = iPos;
		for (int i = 0; i < len; i++) {
			if (info[i].small && info[i].small->pos >= iPos) info[i].small->pos++;
			if (info[i].big   && info[i].big->pos   >= iPos) info[i].big->pos++;
		}
	}

	int currentTotal = hasStraggler ? len + 1 : len;
	std::vector<int> rankToIdx(currentTotal);
	for (int i = 0; i < currentTotal; i++)
		rankToIdx[info[i].big->pos] = i;

	std::vector<int> jOrder = buildJacobsthalOrder(currentTotal);

	for (int i = 0; i < (int)jOrder.size(); i++) {
		int idx = rankToIdx[jOrder[i]];
		if (info[idx].small == NULL) continue;
		int iPos = binaryInsertIntoPrefix(res, res.begin() + info[idx].big->pos,
										  info[idx].small->num, comp);
		for (int j = 0; j < currentTotal; j++) {
			if (info[j].small && info[j].small->pos >= iPos) info[j].small->pos++;
			if (info[j].big   && info[j].big->pos   >= iPos) info[j].big->pos++;
		}
		info[idx].small->pos = iPos;
	}
	return res;
}

static std::vector<int> sortPmergeVector(const std::vector<int>& input, int& comp) {
	if (input.size() <= 1) return input;

	std::vector<node>    pairs;
	std::vector<element> elements;
	pairs.reserve((input.size() + 1) / 2);
	elements.reserve(input.size());

	bool hasStraggler = (input.size() % 2) != 0;

	for (size_t i = 0; i + 1 < input.size(); i += 2) {
		element small, big;
		if (input[i] <= input[i + 1]) { small.num = input[i]; big.num = input[i + 1]; }
		else                           { small.num = input[i + 1]; big.num = input[i]; }
		small.pos = -1; big.pos = -1;
		elements.push_back(small);
		elements.push_back(big);
		node p;
		p.small = &elements[elements.size() - 2];
		p.big   = &elements[elements.size() - 1];
		comp++;
		pairs.push_back(p);
	}
	if (hasStraggler) {
		element big; big.num = input.back(); big.pos = -1;
		elements.push_back(big);
		node p; p.small = NULL; p.big = &elements.back();
		pairs.push_back(p);
	}
	return sortAll(pairs, comp);
}

// ---------- deque variant ----------

static int binaryInsertIntoPrefixDeque(std::deque<int>& mainChain,
										std::deque<int>::iterator endIt,
										int value,
										int& comp)
{
	std::deque<int>::iterator lo = mainChain.begin();
	std::deque<int>::iterator hi = endIt;
	while (lo < hi) {
		std::deque<int>::iterator mid = lo + (hi - lo) / 2;
		++comp;
		if (*mid < value) lo = mid + 1;
		else              hi = mid;
	}
	int res = lo - mainChain.begin();
	mainChain.insert(lo, value);
	return res;
}

static std::deque<int> sortAllDeque(std::vector<node>& info, int& comp) {
	std::deque<int> res;
	if (info.size() == 1) {
		if (info[0].small) {
			res.push_back(info[0].small->num);
			info[0].small->pos = 0;
			res.push_back(info[0].big->num);
			info[0].big->pos = 1;
		} else {
			res.push_back(info[0].big->num);
			info[0].big->pos = 0;
		}
		return res;
	}

	bool hasStraggler = (info.size() % 2) != 0;
	int  len          = (int)info.size();
	if (hasStraggler) len--;

	std::vector<node> pairs;
	for (int i = 0; i + 1 < len; i += 2) {
		node p;
		comp++;
		if (info[i].big->num <= info[i + 1].big->num) {
			p.small = info[i].big;
			p.big   = info[i + 1].big;
		} else {
			p.small = info[i + 1].big;
			p.big   = info[i].big;
		}
		pairs.push_back(p);
	}
	res = sortAllDeque(pairs, comp);

	if (hasStraggler) {
		int iPos = binaryInsertIntoPrefixDeque(res, res.end(), info[len].big->num, comp);
		info[len].big->pos = iPos;
		for (int i = 0; i < len; i++) {
			if (info[i].small && info[i].small->pos >= iPos) info[i].small->pos++;
			if (info[i].big   && info[i].big->pos   >= iPos) info[i].big->pos++;
		}
	}

	int currentTotal = hasStraggler ? len + 1 : len;
	std::vector<int> rankToIdx(currentTotal);
	for (int i = 0; i < currentTotal; i++)
		rankToIdx[info[i].big->pos] = i;

	std::vector<int> jOrder = buildJacobsthalOrder(currentTotal);

	for (int i = 0; i < (int)jOrder.size(); i++) {
		int idx = rankToIdx[jOrder[i]];
		if (info[idx].small == NULL) continue;
		int iPos = binaryInsertIntoPrefixDeque(res, res.begin() + info[idx].big->pos,
											   info[idx].small->num, comp);
		for (int j = 0; j < currentTotal; j++) {
			if (info[j].small && info[j].small->pos >= iPos) info[j].small->pos++;
			if (info[j].big   && info[j].big->pos   >= iPos) info[j].big->pos++;
		}
		info[idx].small->pos = iPos;
	}
	return res;
}

static std::deque<int> sortPmergeDeque(const std::vector<int>& input, int& comp) {
	if (input.size() <= 1) {
		std::deque<int> r(input.begin(), input.end());
		return r;
	}

	std::vector<node>    pairs;
	std::vector<element> elements;
	pairs.reserve((input.size() + 1) / 2);
	elements.reserve(input.size());

	bool hasStraggler = (input.size() % 2) != 0;

	for (size_t i = 0; i + 1 < input.size(); i += 2) {
		element small, big;
		if (input[i] <= input[i + 1]) { small.num = input[i]; big.num = input[i + 1]; }
		else                           { small.num = input[i + 1]; big.num = input[i]; }
		small.pos = -1; big.pos = -1;
		elements.push_back(small);
		elements.push_back(big);
		node p; p.small = &elements[elements.size() - 2]; p.big = &elements[elements.size() - 1];
		comp++;
		pairs.push_back(p);
	}
	if (hasStraggler) {
		element big; big.num = input.back(); big.pos = -1;
		elements.push_back(big);
		node p; p.small = NULL; p.big = &elements.back();
		pairs.push_back(p);
	}
	return sortAllDeque(pairs, comp);
}

// ---------- class ----------

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe& other) : _input(other._input) {}

PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
	if (this != &other)
		_input = other._input;
	return *this;
}

PmergeMe::~PmergeMe() {}

void PmergeMe::parse(int argc, char** argv) {
	for (int i = 1; i < argc; ++i)
		_input.push_back(parsePositiveInt(argv[i]));
}

void PmergeMe::run() {
	std::cout << "Before:";
	for (size_t i = 0; i < _input.size(); ++i)
		std::cout << " " << _input[i];
	std::cout << "\n";

	int compVec = 0;
	std::clock_t t0 = std::clock();
	std::vector<int> sortedVec = sortPmergeVector(_input, compVec);
	std::clock_t t1 = std::clock();

	int compDeq = 0;
	std::clock_t t2 = std::clock();
	std::deque<int> sortedDeq = sortPmergeDeque(_input, compDeq);
	std::clock_t t3 = std::clock();

	(void)compVec; (void)compDeq; (void)sortedDeq;

	std::cout << "After: ";
	for (size_t i = 0; i < sortedVec.size(); ++i)
		std::cout << " " << sortedVec[i];
	std::cout << "\n";

	double usVec = (double)(t1 - t0) * 1000000.0 / (double)CLOCKS_PER_SEC;
	double usDeq = (double)(t3 - t2) * 1000000.0 / (double)CLOCKS_PER_SEC;

	std::cout << "Time to process a range of " << _input.size()
			  << " elements with std::vector : " << usVec << " us\n";
	std::cout << "Time to process a range of " << _input.size()
			  << " elements with std::deque  : " << usDeq << " us\n";
}
