#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

void print_tree(const char *path, int level) {
    struct dirent *entry;
    DIR *dir = opendir(path);

    if (dir == NULL) {
        perror("opendir failed");
        return;
    }

    while((entry = readdir(dir)) != NULL) {

        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) 
            continue;

        for (int i = 0; i < level; i++) {
            printf(" ");
        }

        printf("%s\n", entry->d_name);

        struct stat path_start;
        char newPath[1024];
        snprintf(newPath, sizeof(newPath), "%s/%s", path, entry->d_name);
        if (stat(newPath, &path_start) == 0 && S_ISDIR(path_start.st_mode)) {
            print_tree(newPath, level+1);
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    print_tree(".", 0);
    return 0;
}