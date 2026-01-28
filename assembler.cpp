#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <unordered_map>
#include <vector>

#define BINST 5
#define BARG 16

#define ARGVAL 1
#define ARGMEM 2
#define ARGREG 3

const std::array<std::string, 21> INSTRUCTIONS = {
	"noop", "add", "sub", "mul", "div", "mod", "mld",
	"rld",	"out", "mov", "hlt", "jmp", "je",  "jne",
	"jgt",	"jlt", "mst", "rst", "inc", "dec", "read"};

std::vector<std::string> lex(std::string line) {
	std::vector<std::string> toks;
	std::string ctok = "";
	int i = 0;
	while (i < line.size()) {
		if (line[i] == ' ') {
			if (!ctok.empty()) {
				toks.push_back(ctok);
				ctok = "";
			}
		} else if (line[i] == '#') { // Comments
			break;
		} else {
			ctok += line[i];
		}
		i++;
	}

	if (!ctok.empty()) {
		toks.push_back(ctok);
	}

	return toks;
}

enum class PreType { None, Label, Variable, Expand };

struct Preprocessed {
	PreType type = PreType::None;
	std::string name;
	size_t val;
	std::vector<std::vector<std::string>> extratoks;
};

uint16_t parse_arg(std::string tok,
				   std::unordered_map<std::string, size_t> labels, int cline) {
	if (labels.find(tok) != labels.end()) {
		return labels[tok];
	}
	if (tok[0] == 'r') {
		return (std::stoi(tok.substr(1)) << 2) + ARGREG;
	} else if (tok[0] == 'm') {
		return (std::stoi(tok.substr(1)) << 2) + ARGMEM;
	} else if (tok[0] == 'l') {
		return ((cline + std::stoi(tok.substr(1))) << 2) + ARGVAL;
	}

	std::cout << "Literal found: " << tok << "\n";
	std::cout << "Value: " << (std::stoi(tok) << 2) + ARGVAL << "\n";
	return (std::stoi(tok) << 2) + ARGVAL;
}

Preprocessed preprocess(std::vector<std::string> toks, size_t cline) {
	if (toks.size() < 2)
		return {};
	if (toks[0] == "label") {
		return {PreType::Label, toks[1], (cline << 2) + ARGVAL};
	} else if (toks[0] == "var") {
		std::vector<std::vector<std::string>> extra = {};
		if (toks.size() == 4) {
			extra = {{"mov", toks[2], toks[3]}};
		}
		return {PreType::Variable, toks[1], parse_arg(toks[2], {}, cline),
				extra};
	} else if (toks[0] == "times") {
		return {PreType::Expand,
				"",
				{},
				std::vector<std::vector<std::string>>(std::stoi(toks[1]),
													  {toks[2]})};
	}
	return {};
}

uint64_t parse(std::vector<std::string> toks,
			   std::unordered_map<std::string, size_t> labels, int cline) {
	uint64_t res = 0;
	uint16_t inst;

	auto instfind =
		std::find(INSTRUCTIONS.cbegin(), INSTRUCTIONS.cend(), toks[0]);
	bool isinst = (instfind != INSTRUCTIONS.cend());

	if (!isinst && toks.size() == 1) {
		return std::stoi(toks[0]);
	}

	inst = std::distance(INSTRUCTIONS.cbegin(), instfind);

	for (int i = toks.size() - 1; i > 0; --i) {
		res += parse_arg(toks[i], labels, cline);
		res <<= BARG;
	}
	return (res >> (BARG - BINST)) + inst;
}

int main(int argc, char *argv[]) {
	std::ifstream file{std::string(argv[1])};
	std::vector<std::vector<std::string>> linetoks;
	std::unordered_map<std::string, size_t> labels;
	int linenum = 1;

	std::string cline;
	while (std::getline(file, cline)) {
		auto toks = lex(cline);
		if (toks.size() == 0)
			continue;
		Preprocessed l = preprocess(toks, linenum);
		if (l.type == PreType::None) {
			linenum++;
			linetoks.push_back(toks);
		} else {
			if (!l.extratoks.empty()) {
				linetoks.insert(linetoks.end(), l.extratoks.begin(),
								l.extratoks.end());
				linenum += l.extratoks.size();
			}
			if (l.type != PreType::Expand)
				labels[l.name] = l.val;
		}
	}

	std::vector<uint64_t> res{};

	std::cout << "--- Labels ---\n";
	for (auto &i : labels) {
		std::cout << i.first << ": " << i.second << "\n";
	}

	std::cout << "\n";

	int l = 1;
	for (auto &line : linetoks) {
		uint64_t parsed = parse(line, labels, l++);
		// std::cout << parsed << ", ";
		res.push_back(parsed);
	}

	std::cout << "\n";
	for (auto &i : res) {
		std::cout << i << ", ";
	}
}
