#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <curl/curl.h>

bool is_punctuation(char c)
{
	return c == '.' || c == ',' || c == ';' || c == ':' || c == '!' || c == '?' || c == '"' || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}' || c == '/' || c == '\\' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*' || c == '+' || c == '=';
}
std::string stripper(std::string text)
{
	std::string cleantext;
    bool insidetag = false;
    bool comment = false;
    bool style = false;
    bool script = false;
    //stripping html tags and comments
    for (int i = 0; i < text.length(); ++i)
    {
        // Removing comments
        if (comment)
        {
            if (i + 2 < text.length() && text.compare(i, 3, "-->") == 0)
            {
                comment = false;
                i += 2;
                cleantext += ' ';
            }
        }
        // Removing style content
        else if (style)
        {
            if (text.compare(i, 7, "</style") == 0)
            {
                style = false;
                i += 7;
                cleantext += ' ';
            }
        }
        // Removing script content
        else if (script)
        {
            if (text.compare(i, 8, "</script") == 0)
            {
                script = false;
                i += 8;
                cleantext += ' ';
            }
        }
        // Removing normal tags
        else if (insidetag)
        {
            if (text[i] == '>')
            {
                insidetag = false;
                cleantext += ' ';
            }
        }
        else
        {
            // Checking for comment start
            if (text.compare(i, 4, "<!--") == 0)
            {
                comment = true;
                i += 3;
            }
            // Checking for style start
            else if (text.compare(i, 6, "<style") == 0)
            {
                style = true;
                i += 6;
            }
            // Checking for script start
            else if (text.compare(i, 7, "<script") == 0)
            {
                script = true;
                i += 7;
            }
            // Checking for normal tag
            else if (text[i] == '<')
            {
                insidetag = true;
            }
            // Keeping readable text
            else
            {
                cleantext += text[i];
            }
        }
    }
	return cleantext;
}

std::vector<std::string> tokenize(std::string path)
{
    std::fstream obj;
    std::string str, text, result;
    obj.open(path, std::ios::in);  //opening file
    //checking if file can be opened or not
    if (!obj.is_open())
    {
        std::cout << "File is not available.";
        return {};					//display message and return
    }
    //converting file into string
    while (getline(obj, str))
        text += str + '\n';
    //checking if file is empty or not
    if (text.empty())
    {
        std::cout << "File is empty.";
        return {};
    }
    //converting string into lower case
    for (int i = 0; i < text.length();++i)
    {
        if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] += 32;
    }
    //if file is html
    if (path.ends_with(".html") || path.ends_with(".htm"))
		result = stripper(text);
    else
        result = text;

    obj.close();
    //Tokenization
    std::vector<std::string> tokens;
    std::string word;
    tokens.push_back("<s>");
    for (int i = 0; i < result.length(); ++i)
    {
        // Tokenizing based on whitespace and punctuation
        if (result[i] == ' ' || result[i] == '\n' || result[i] == '\t')
        {
            if (!word.empty() && word.length() > 2)
                tokens.push_back(word);
            word.clear();
        }
        // Tokenizing based on punctuation other than ' - _
        else if (is_punctuation(result[i]))
        {
            if (!word.empty())
            {
                tokens.push_back(word);
                word.clear();
            }
            tokens.push_back(std::string(1, result[i]));
            // Adding <s> token for sentence-start
            if (result[i] == '.' || result[i] == '?' || result[i] == '!')
                tokens.push_back("<s>");
        }
        // Tokenizing based on other characters
        else
        {
            word += result[i];
        }
    }
    if (!word.empty() && word.length() > 2)
        tokens.push_back(word);
    return tokens;
}