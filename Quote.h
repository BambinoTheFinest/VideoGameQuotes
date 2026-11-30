#pragma once
#include <string>
#include <vector>

struct Quote
{
	std::string quote;
	std::string author;
	std::string media;
};

long long getUnixTimestamp();

// Creates vector from .txt file
std::vector<Quote> createList(std::string& filepath);

std::ostream& operator <<(std::ostream& os, const Quote& entry);

// Game functions
void memoryGame(Quote& selection);

void typeTest(Quote& selection);