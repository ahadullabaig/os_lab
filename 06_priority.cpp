#include <bits/stdc++.h>

using namespace std;

int n, at[20], bt[20], rt[20], ct[20], pr[20];

int main()
{
    cout << "Enter number of processes: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter arrival time, burst time and priority of P" << i + 1 << " (lower = higher priority): ";
        cin >> at[i] >> bt[i] >> pr[i];
        rt[i] = bt[i];
    }

    int t = 0, finished = 0;

    while (finished < n)
    {
        int p = -1;   // pick: arrived, not finished, HIGHEST PRIORITY (lowest number)

        for (int i = 0; i < n; i++)
        {
            if (rt[i] > 0 && at[i] <= t && (p == -1 || pr[i] < pr[p]))
            {
                p = i;
            }
        }

        if (p == -1)
        {
            t++;
            continue;
        }   // CPU idle

        t += bt[p];                       // run the whole burst

        rt[p] = 0;
        ct[p] = t;
        finished++;
    }

    float totalTat = 0, totalWt = 0;

    cout << "P\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++)
    {
        int tat = ct[i] - at[i];
        int wt = tat - bt[i];

        totalTat += tat;
        totalWt += wt;

        cout << "P" << i + 1 << "\t" << at[i] << "\t" << bt[i] << "\t" << ct[i] << "\t" << tat << "\t" << wt << "\n";
    }

    cout << "Average TAT = " << totalTat / n << "\n";
    cout << "Average WT = " << totalWt / n << "\n";
}
