#pragma once
#include<iostream>
#include<string>
#include<unordered_map>
#include <map>
#include<vector>

class model
{
private:
	int totalWords;
	int order;
	std::unordered_map<std::string, int> contextTotal;
	std::unordered_map<std::string, int> unigram;
	std::unordered_map<std::string, std::unordered_map<std::string, int>> next;
	std::map<std::string, int> vocab;
	std::unordered_map<std::string,std::vector<std::pair<std::string, int>>> topNext; 
	
	
	//function that join words into single string
	std::string joinWords(const std::vector<std::string>& token, int start, int len)const
	{
		if (start < 0 || len <= 0 || start + len > token.size())
			return "";
		std::string key;
		for (int j = start; j < start + len; ++j)
		{
			key += token[j];
			if (j < start + len - 1)
				key += " ";
		}
		return key;
	}
public:
	model(int order)
	{
		this->order = order;
		totalWords = 0;
	}
	void clear()
	{
		totalWords = 0;
		contextTotal.clear();
		unigram.clear();
		next.clear();
		vocab.clear();
		topNext.clear();
	}

	//ngras model train
	void train(const std::vector<std::string>& tokens)
	{
		clear(); 
		int n = tokens.size();
		int sentStart = 0;
		for(int p = 0; p < n; ++p)
		{
			if (tokens[p] == "<s>") {
				sentStart = p;
				continue;
			}
			unigram[tokens[p]]++;
			totalWords++;
			for(int L = 1; L <= order; ++L)
			{
				int st = p - L;
				if(st < sentStart)
					break;
				std::string ctx = joinWords(tokens, st, L);
				next[ctx][tokens[p]]++;
				contextTotal[ctx]++;
			}
		}
	}
	int getOrder()const {
		return order;
	}
	int getTotalWords()const {
		return totalWords;
	}
};