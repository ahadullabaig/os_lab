#include <bits/stdc++.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>
using namespace std;

int main() {
    int id = shmget(IPC_PRIVATE, 100, IPC_CREAT | 0666);   // create 100-byte segment
    char *mem = (char *)shmat(id, NULL, 0);                // attach it

    if (fork() == 0) {                                     // child: WRITES
        cout << "Child: enter a message: ";
        cin.getline(mem, 100);
        return 0;
    }
    wait(NULL);                                            // parent: waits, then READS
    cout << "Parent read from shared memory: " << mem << endl;

    shmdt(mem);                                            // detach
    shmctl(id, IPC_RMID, NULL);                            // delete segment
}
