
#include <string.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <limits.h> 
#ifndef DT_REG
#define DT_REG 8
#endif
#ifndef DT_DIR
#define DT_DIR 4
#endif
#ifdef _WIN32
    #define CLEAR_COMMAND "cls"
#else
    #define CLEAR_COMMAND "clear"
#endif
#ifndef PATH_MAX
#define PATH_MAX 4096
#endif
#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(path) _mkdir(path)
#else
    #include <sys/stat.h>
    #define MKDIR(path) mkdir(path, 0755)
#endif





DIR* currentDIR;
char currentPath[PATH_MAX];

typedef enum Errors
{
    OK,
    NOT_A_DIR,
    NOT_FOUND,
    INVALID_ARGUMENTS,
    COMMAND_NOT_FOUND,
    ALREADY_EXISTS
} Errors;

int _mkdir(char* name)
{
    rewinddir(currentDIR);

    struct dirent* entry;
    while((entry = readdir(currentDIR)) != NULL)
    {
        if(strcmp(name, entry->d_name) == 0)
            return ALREADY_EXISTS;
    }

    char fullpath[4096];
    snprintf(fullpath, sizeof(fullpath), "%s/%s", currentPath, name);

    if(MKDIR(fullpath) != 0) {
        perror("mkdir failed");
        return NOT_FOUND;
    }

    return OK;
}
int _touch(char* name)
{
    rewinddir(currentDIR);  

    struct dirent* entry;
    while((entry = readdir(currentDIR)) != NULL)
    {
        if(strcmp(name, entry->d_name) == 0)
            return ALREADY_EXISTS;
    }

    char fullpath[4096];
    snprintf(fullpath, sizeof(fullpath), "%s/%s", currentPath, name);

    FILE* file = fopen(fullpath, "a");
    if(!file) return NOT_FOUND;
    fclose(file);

    return OK;
}
void printDirectoryContents(void)
{
    rewinddir(currentDIR);

        struct dirent *entry;
        while((entry = readdir(currentDIR)) != NULL)
        {
            printf("%s - ", entry->d_name);
            switch(entry->d_type)
            {
                case DT_REG: printf("FILE\n"); break;
                case DT_DIR: printf("DIR\n"); break;
                default: printf("OTHER\n"); break;
            }
        }
}

int clearScreen(void)
{
    system(CLEAR_COMMAND);
    return OK;
}

int deleteDirectory(char* path)
{
    struct dirent* entry;
    DIR* directory = opendir(path);
    if(!directory) return NOT_FOUND;

    char fullpath[4096];

    while((entry = readdir(directory))!= NULL)
    {
        if(strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name,"..")==0)
            continue;
        
        snprintf(fullpath, sizeof(fullpath),"%s/%s", path, entry->d_name);

        struct stat st;
        stat(fullpath, &st);
        
        if(S_ISDIR(st.st_mode))
        {
            deleteDirectory(fullpath);
        }
        else
        {
            remove(fullpath);
        }
    }


    closedir(directory);
    return rmdir(path);
}


int cd(char* directoryName)
{
    char tmp[4096];


    snprintf(tmp, sizeof(tmp), "%s/%s", currentPath, directoryName);

    char resolved[PATH_MAX];
    if(realpath(tmp, resolved) == NULL) {
        return NOT_FOUND;
    }

    struct stat st;
    if(stat(resolved, &st) != 0)
        return NOT_FOUND;
    if(!S_ISDIR(st.st_mode))
        return NOT_A_DIR;


    DIR* targetDIR = opendir(resolved);
    if(!targetDIR)
        return NOT_FOUND;

    closedir(currentDIR);
    currentDIR = targetDIR;

    snprintf(currentPath, sizeof(currentPath), "%s", resolved);

    return OK;
}


int _exec(char* command)
{
    command[strcspn(command, "\n")] = 0; 
    char* ptr;
    char** splt = malloc(sizeof(char*) * 20);
    char* token = __strtok_r(command," ",&ptr);
    int argc = 0;
    while(token != NULL)
    {
        splt[argc++] = token;
        token = __strtok_r(NULL," ", &ptr);
    }

    if(strcmp(splt[0], "ls")==0)
    {
        if(argc != 1) return INVALID_ARGUMENTS;
        printDirectoryContents();
        return OK;
    }
    else if(strcmp(splt[0], "cd")==0)
    {
        if(argc != 2) return INVALID_ARGUMENTS;
        return cd(splt[1]);
    }
    else if(strcmp(splt[0], "rm") == 0)
    {
        if(argc != 2) return INVALID_ARGUMENTS;

        char tmp[4096];
        snprintf(tmp, sizeof(tmp), "%s/%s", currentPath, splt[1]);

        struct stat st;
        if(stat(tmp,&st) != 0) 
            return NOT_FOUND;

        if(S_ISDIR(st.st_mode))
        {
            if(deleteDirectory(tmp) != 0)
                return NOT_FOUND;
        }
        else
        {
            if(remove(tmp) != 0)
                return NOT_FOUND;
        }

        return OK;
    }
    else if(strcmp(splt[0], "clear")==0)
    {
        return clearScreen();
    }
    else if(strcmp(splt[0], "touch")==0)
    {
        if(argc != 2)
            return INVALID_ARGUMENTS;
        return _touch(splt[1]);
    }
    else if(strcmp(splt[0], "mkdir")==0)
    {
        if(argc != 2) return INVALID_ARGUMENTS;



        
        return _mkdir(splt[1]);
    }
    else if(strcmp(splt[0], "touch") == 0)
    {
        if(argc != 2)
            return INVALID_ARGUMENTS;
        
        return _touch(splt[1]);
    }
    else
    {
        return COMMAND_NOT_FOUND;
    }

    free(splt);
}

int main()
{
    char cwd[PATH_MAX];
    if(getcwd(cwd,sizeof(cwd))!=NULL)
    {
        strcpy(currentPath,cwd);    
    }
    currentDIR = opendir(currentPath);
    
    if(!currentDIR)
    {
        printf("failed to open directory\n");
        return 1;
    }

    char command[128];
    while(1)
    {
        printf("%s$", currentPath);
        fgets(command, 128, stdin);

        int status = _exec(command);

        switch (status)
        {
            case NOT_A_DIR:
                printf("Not a directory!\n");
                break;
            case NOT_FOUND:
                printf("Not found!\n");
                break;
            case INVALID_ARGUMENTS:
                printf("Invalid arguments!\n");
                break;
            case COMMAND_NOT_FOUND:
                printf("Invalid command!\n");
                break;
            case ALREADY_EXISTS:
                printf("Object already exists!\n");
                break;
        }
    }

    closedir(currentDIR);

    return 0;
}