#include <bits/stdc++.h>

using namespace std;

int nb, np, block[20], proc[20], used[20];

int main()
{
    cout << "Enter number of blocks: ";
    cin >> nb;

    cout << "Enter block sizes: ";

    for (int i = 0; i < nb; i++)
    {
        cin >> block[i];
    }

    cout << "Enter number of processes: ";
    cin >> np;

    cout << "Enter process sizes: ";

    for (int i = 0; i < np; i++)
    {
        cin >> proc[i];
    }

    cout << "Process\tSize\tBlock\tFragment\n";

    for (int i = 0; i < np; i++)
    {
        int b = -1;   // SMALLEST free block that is big enough

        for (int j = 0; j < nb; j++)
        {
            if (!used[j] && block[j] >= proc[i] && (b == -1 || block[j] < block[b]))
            {
                b = j;
            }
        }

        cout << "P" << i + 1 << "\t" << proc[i] << "\t";

        if (b == -1)
        {
            cout << "Not allocated\n";
        }
        else
        {
            used[b] = 1;
            cout << "B" << b + 1 << "\t" << block[b] - proc[i] << "\n";
        }
    }
}
