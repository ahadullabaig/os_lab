#include <bits/stdc++.h>

using namespace std;

int n, at[20], bt[20], rt[20], ct[20], inq[20];

int main()
{
    cout << "Enter number of processes: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter arrival time and burst time of P" << i + 1 << ": ";
        cin >> at[i] >> bt[i];
        rt[i] = bt[i];
    }

    int tq;
    cout << "Enter time quantum: ";
    cin >> tq;

    queue<int> q;
    int t = 0, finished = 0;

    while (finished < n)
    {
        for (int i = 0; i < n; i++)       // add newly arrived processes to queue
        {
            if (!inq[i] && at[i] <= t)
            {
                q.push(i);
                inq[i] = 1;
            }
        }

        if (q.empty())
        {
            t++;
            continue;
        }   // CPU idle

        int p = q.front();
        q.pop();

        int run = min(tq, rt[p]);         // run for one quantum (or less)
        rt[p] -= run;

        for (int k = 0; k < run; k++)     // advance 1 unit at a time, so processes arriving
        {                                 // during this slice join in arrival order (before p)
            t++;

            for (int i = 0; i < n; i++)
            {
                if (!inq[i] && at[i] <= t)
                {
                    q.push(i);
                    inq[i] = 1;
                }
            }
        }

        if (rt[p] > 0)
        {
            q.push(p);                    // not done: back of the queue
        }
        else
        {
            ct[p] = t;
            finished++;
        }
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
