#include "headers.h"

char** makeExecutablesList(){
    char* localPath = getenv("PATH");
    char* copy_localPath = strdup(localPath);
    char* dir;
    DIR* currDir;
    struct dirent* entry;
    char fullPath[4096];
    struct stat st;
    size_t capacity = 1;

    char** list = NULL;
    char* filename;
    size_t count = 0;
    char** temp = malloc(capacity * sizeof(char*));

    while ((dir = strsep(&copy_localPath, ":")) != NULL)
    {
        //printf("%s\n", dir);
        if((currDir = opendir(dir)) != NULL){
            int currDir_fd = dirfd(currDir);
            while ((entry = readdir(currDir)) != NULL)
            {
                // //filename = strdup(entry->d_name);
                // snprintf(fullPath, sizeof(fullPath), "%s/%s", dir, entry->d_name);
                // //printf("%s\n", fullPath);
                // //printf("Before if : %s\n", filename);
                // if(access(fullPath, X_OK) == 0){
                //     temp = realloc(list, (count + 1) * sizeof(char*));
                //     if (temp == NULL) {
                //         printf("Return failed\n");
                //         return NULL;
                //     }
                //     list = temp;
                //     list[count] = strdup(entry->d_name);
                //     count++;
                // }
                if(fstatat(currDir_fd, entry->d_name, &st, 0) == 0 && S_ISREG(st.st_mode) && faccessat(currDir_fd, entry->d_name, X_OK, 0) == 0){
                    
                    if (temp == NULL) {
                        printf("Return failed\n");
                        return NULL;
                    }
                    list = temp;
                    list[count] = strdup(entry->d_name);
                    count++;
                    if(count == capacity){
                        capacity *= 2;
                        temp = realloc(list, (capacity) * sizeof(char*));
                    }
                }
            }
            closedir(currDir);
        }
    }

    // for(int i = 0; i<count; i++){
    //     printf("%s\n", list[i]);
    // }
    temp = realloc(list, (count + 1) * sizeof(char*));
    if (temp == NULL) {
        printf("Return failed\n");
        return NULL;
    }
    list = temp;
    list[count] = NULL;
    return list;
}

// int main(){
//     char** list;
//     makeList(list);
//     return 0;
// }