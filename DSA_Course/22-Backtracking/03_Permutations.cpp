#include<iostream>
#include<string>
using namespace std;

// Approach 1: Using a visited array

void Permutations(string str, string result, bool visited[])
{
    if(result.length() == str.length())
    {
        cout << result << endl;
        return;
    }

    for(int i = 0; i < str.length(); i++)
    {
        if(visited[i] == false)
        {
            visited[i] = true;

            Permutations(str, result + str[i], visited);

            // Backtrack

            visited[i] = false;
        }
    }
}

// Approach 2: Using swapping

void Swap(char &a, char &b)
{
    char temp = a;
    a = b;
    b = temp;
}

void PermutationsBySwap(string &str, int index)
{
    if(index == str.length())
    {
        cout << str << endl;
        return;
    }

    for(int i = index; i < str.length(); i++)
    {
        Swap(str[index], str[i]);

        PermutationsBySwap(str, index + 1);

        // Backtrack

        Swap(str[index], str[i]);
    }
}

// Approach 3: Unique permutations using a bounding condition

void UniquePermutations(string &str, int index)
{
    if(index == str.length())
    {
        cout << str << endl;
        return;
    }

    bool used[256] = {false};

    for(int i = index; i < str.length(); i++)
    {
        unsigned char ch = str[i];

        // Avoid choosing the same character
        // more than once at the same level.

        if(used[ch] == false)
        {
            used[ch] = true;

            Swap(str[index], str[i]);

            UniquePermutations(str, index + 1);

            // Backtrack

            Swap(str[index], str[i]);
        }
    }
}

int main()
{
    string str;

    cout << "Enter a string: ";
    cin >> str;

    int n = str.length();

    bool visited[100] = {false};

    cout << "\nPermutations using visited array:\n";
    Permutations(str, "", visited);

    cout << "\nPermutations using swapping:\n";
    PermutationsBySwap(str, 0);

    cout << "\nUnique permutations:\n";
    UniquePermutations(str, 0);

    return 0;
}