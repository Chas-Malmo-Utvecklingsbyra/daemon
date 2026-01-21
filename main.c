#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        printf("Usage: %s <input> <args>\n", argv[0]);
        return -1;
    }

    pid_t pid = fork();

    if (pid < 0)
    {
        printf("Fork failed\n");
        return -1;
    }
    
    if (pid == 0)
    {
        char* args[argc];
        
        int i;
        for (i = 0; i < argc - 1; i++)
        {
            args[i] = argv[i + 1];
        }
        args[argc - 1] = NULL;
        
        int result = execv(args[0], args); // args[0] is path to program
        printf("Error: %d\n", errno);
    }

    
    return 0;
}