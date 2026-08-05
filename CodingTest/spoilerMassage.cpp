#include <string>
#include <vector>
#include <iostream>

using namespace std;

int solution(string message, vector<vector<int>> spoiler_ranges) {

    vector<vector<char>> wordList;
    vector<char> wordMemory;
    vector<bool> spoiler;
    int count = 0;
    int spoilerCount = 0;
    bool spo = false;
    bool endSpo = false;
    for (vector<int>& a : spoiler_ranges)
    {
        ++a[0];
        ++a[1];
    }
    for ( char character : message )
    {
        if (character == '\t')
        {
            continue;
        }
        if (count == spoiler_ranges[spoilerCount][0]) spo = true;
        if (count == spoiler_ranges[spoilerCount][1])
        {
            endSpo = true;
            spo = false;
            if(spoilerCount < spoiler_ranges.size() - 1)
            ++spoilerCount;
        }       
        else if (character != ' ' && character != '\0')
            wordMemory.emplace_back(character);
        else
        {
            wordList.emplace_back(wordMemory);
            if (endSpo == true && spo == false) spoiler.emplace_back(true);
            else spoiler.emplace_back(spo);
            endSpo = false;
            wordMemory.clear();
        }
    }
    wordList.emplace_back(wordMemory);
    if (endSpo == true && spo == false) spoiler.emplace_back(true);
    else spoiler.emplace_back(spo);

    bool distinguish = true;
    int importantWord = 0;
    for (int i = 0; i < wordList.size(); i++)
    {
        if (spoiler[i] == true)
        {
            distinguish = true;
            for (int j = 0; j < wordList.size(); j++)
            {
                if (i == j) continue;
                if (wordList[i] == wordList[j])
                {
                    distinguish = false;
                    break;
                }
            } 
            if (distinguish == true) ++importantWord;
        }
        
    }
    return importantWord;
}

int main()
{
    string a = "	here is muzi here is a secret message";
    vector<vector<int>> b;
    b.push_back({ 0,3 });
    b.push_back({ 22,28 });

    std::cout << solution(a, b);

    
}