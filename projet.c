#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

import fonction.c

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
        close(fd);
    }
    char *buffer = malloc(size + 1);
    if (buffer = NULL){
        write(2, "ERREUR\n", 8)
        exit(84);
        close(fd);
    }
    int r = read(fd, buffer, size);
    if (r == -1){
        write(2, "ERREUR", 8);
        exit(84);
        close(fd);
    }
    if (r != size){
        write(2, "ERREUR\n", 8);
        exit(84);
        close(fd);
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
    int expected = avoir_nbr(tab[0]);
    if (expected <= 0){
        write(2, "ERREUR\n", 7);
        exit(84);
    }
    int real = 0;
    int i = 1;
    while (tab[i] != NULL){
        real++;
        i++;
    }
    if (real != expected){
        write(2, "ERREUR", 7);
        exit(84)
    }
    int len = my_strlen(tab[1]);
    for (int n = 2; n <= expected; n++){
        if (my_strlen(tab[n]) != len){
            write(2, "ERREUR\n", 7);
            exit(84);
        }
    }
    for (int j = 1; j <= expected; j++){
        for (int k = 0; tab[j][k] != '\0'; k++){
            if (tab[j][k] != '.' && tab[j][k] != 'o'){
                write(2, "ERREUR\n", 7);
                exit(84);
            }
        }
    }
    return 1; //map valide

}
int **convertir_map(char **tab){
    int lignes = avoir_nbr(tab[0]);
    int colones = my_strlen(tab[1]);
    int **map = malloc(lignes * sizeof(int *));
    for int i = 0; i < lignes; i++){
        map[i] = malloc(colones * sizeof(int));
    }
    for (int n = 0; n < lignes; n++){
        for (int j = 0; j < colones; j++){
            if (tab[n + 1][j] == '.'){
                map[n][j] = 1;
            }else{
                map[n][j] = 0;
            }
        }
    }
    return map;
}
