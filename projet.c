#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int taille_fichier(const char *path){
    if (path == NULL){
        write(2, "ERREUR\n", 8);
        exit(84);
    }
    struct stat st;
    if (stat(path, &st) == -1){
        write(2, "ERREUR\n", 8);
        exit(84);
        
    }
    int size = st.st_size;
    if (size <= 0){
        write(2, "ERREUR\n", 8);
        exit(84);
    }
    
    return size;
}
char *read_file(const char *filepath, int size){
    int fd = open(filepath, O_RDONLY);

    if (fd == -1){
        write(2, "ERREUR\n", 8);
        exit(84);
    }
    char *buffer = malloc(size + 1);
    if (buffer = NULL){
        write(2, "ERREUR\n", 8)
        exit(84);
    }
    int r = read(fd, buffer, size);
    if (r == -1){
        write(2, "ERREUR", 8);
        exit(84);
    }
    if (r != size){
        write(2, "ERREUR\n", 8);
        exit(84);
    }
    buffer[size]= '\0';
    close(fd);
    return buffer;
}
int count_lines(char *buffer){
    int count = 0;
    int i = 0;
    while (buffer[i] != '\0'){
        if (buffer[i] == '\n'){
            count++;
        }
        i++
    }
    return count;
}
char **split_lines(char *buffer){
    int lines = count_lines(buffer);
    char **tab = malloc((lines + 1) * sizeof(char *));
    int i = 0;
    int n = 0;
    tab[n] = buffer;
    while (buffer[i] != '\0'){
        if (buffer[i] = '\n'){
            buffer[i] = '\0'
            n++;
            tab[n] = &buffer[i+1];
        }
        i++
    }
    tab[n + 1] = NULL
    return tab
}
int map_valide(char **tab){
    int i = count_lines(tab[0]);
    if ((count_lines -1) != i ){
        write(1, "les lignes ne sont pas egales\n", 30);
        exit(84);
    }
}