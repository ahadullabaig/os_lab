#include <bits/stdc++.h>

using namespace std;

int wait(int s) // semaphore wait (P)
{ 
    return --s;
}

int signal(int s) // semaphore signal (V)
{ 
    return ++s; 
}

int main() 
{
    int mutex = 1, full = 0, empty = 3, x = 0, ch;   // buffer size = 3

    cout << "1.Produce  2.Consume  3.Exit\n";
    
    while (true)
    {
        cout << "Enter choice: ";
        cin >> ch;
    
        if (ch == 1)
        {
            if (mutex == 1 && empty != 0)
            {
                empty = wait(empty);
                mutex = wait(mutex);
            
                x++;
            
                cout << "Produced item " << x << "\n";
            
                mutex = signal(mutex);
                full = signal(full);
            }
            else cout << "Buffer is full\n";
        }

        else if (ch == 2)
        {
            if (mutex == 1 && full != 0)
            {
                full = wait(full);
                mutex = wait(mutex);
            
                cout << "Consumed item " << x << "\n";
            
                x--;
            
                mutex = signal(mutex);
                empty = signal(empty);
            }
            else cout << "Buffer is empty\n";
        }
        
        else break;   // 3 (or anything else) exits
    }
}
