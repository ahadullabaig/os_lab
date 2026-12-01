#include <bits/stdc++.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

int main()
{
    // opendir, readdir, closedir: list files in a directory
    char name[100];

    cout << "Enter directory name: ";
    cin >> name;

    DIR *dir = opendir(name);

    if (dir == NULL)
    {
        cout << "Cannot open directory" << endl;
        exit(1);
    }
    
    dirent *entry;
    
    while ((entry = readdir(dir)) != NULL)
    {
        cout << entry -> d_name << endl;
    }
    
    closedir(dir);

    // fork, getpid, exit
    pid_t pid = fork();

    if (pid == 0)
    {
        cout << "Child process, PID = " << getpid() << endl;
        exit(0);
    }

    wait(NULL);

    cout << "Parent process, PID = " << getpid() << endl;
}
