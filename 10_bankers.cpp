#include <bits/stdc++.h>

using namespace std;

int n, m, alloc[10][10], mx[10][10], need[10][10], avail[10], done[10], seq[10];

int main()
{
    cout << "Enter number of processes and resources: ";
    cin >> n >> m;

    cout << "Enter allocation matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> alloc[i][j];
        }
    }

    cout << "Enter max matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> mx[i][j];
        }
    }

    cout << "Enter available resources:\n";

    for (int j = 0; j < m; j++)
    {
        cin >> avail[j];
    }

    cout << "Need matrix:\n";                     // need = max - alloc

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            need[i][j] = mx[i][j] - alloc[i][j];
            cout << need[i][j] << " ";
        }

        cout << "\n";
    }

    int finished = 0;

    while (finished < n)
    {
        bool found = false;

        for (int i = 0; i < n; i++)
        {
            if (done[i])
            {
                continue;
            }

            bool ok = true;                       // can its need be met?

            for (int j = 0; j < m; j++)
            {
                if (need[i][j] > avail[j])
                {
                    ok = false;
                }
            }

            if (ok)                               // run it, it releases its resources
            {
                for (int j = 0; j < m; j++)
                {
                    avail[j] += alloc[i][j];
                }

                done[i] = 1;
                seq[finished++] = i;
                found = true;
            }
        }

        if (!found)
        {
            cout << "System is NOT in a safe state\n";
            return 0;
        }
    }

    cout << "System is in a safe state\nSafe sequence: ";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << seq[i] << " ";
    }

    cout << "\n";
}
