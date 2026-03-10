#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "fonction.h"
#include <stdio.h>

int taille_fichier(const char *path){
    if (path == NULL){
        write(2, "ERREUR\n", 7);
        exit(84);
    }
    struct stat st;
    if (stat(path, &st) == -1){
        write(2, "ERREUR\n", 7);
        exit(84);
        
    }
    int size = st.st_size;
    if (size <= 0){
        write(2, "ERREUR\n", 7);
        exit(84);
    }
    
    return size;
}
char *read_file(const char *filepath, int size){
    int fd = open(filepath, O_RDONLY);

    if (fd == -1){
        write(2, "ERREUR\n", 7);
        exit(84);
        close(fd);
    }
    char *buffer = malloc(size + 1);
    if (buffer == NULL){
        write(2, "ERREUR\n", 7);
        exit(84);
        close(fd);
    }
    int r = read(fd, buffer, size);
    if (r == -1){
        write(2, "ERREUR", 7);
        exit(84);
        close(fd);
    }
    if (r != size){
        write(2, "ERREUR\n", 7);
        exit(84);
        close(fd);
    }
    buffer[size]= '\0';
    close(fd);
    return buffer;
}

char **split_lines(char *buffer)
{
    int lines = count_lines(buffer);
    char **tab = malloc((lines + 2) * sizeof(char *));
    int i = 0;
    int n = 0;
    tab[n] = buffer;
    while (buffer[i] != '\0') {
        if (buffer[i] == '\n') {
            buffer[i] = '\0';
            if (buffer[i + 1] != '\0' && buffer[i + 1] != '\n') {
                n++;
                tab[n] = &buffer[i + 1];
            }
        }
        i++;
    }
    tab[n + 1] = NULL;
    return tab;
}
int map_valide(char **tab)
{
    int expected = avoir_nbr(tab[0]);
    if (expected <= 0) {
        write(2, "ERREUR\n", 7);
        exit(84);
    }
    int real = 0;
    int i = 1;
    while (tab[i] != NULL) {
        if (my_strlen(tab[i]) > 0)
            real++;
        i++;
    }
    if (real != expected) {
        write(2, "ERREUR\n", 7);
        exit(84);
    }
    int len = my_strlen(tab[1]);
    for (int n = 2; n <= expected; n++) {
        if (my_strlen(tab[n]) != len) {
            write(2, "ERREUR\n", 7);
            exit(84);
        }
    }
    for (int j = 1; j <= expected; j++) {
        for (int k = 0; tab[j][k] != '\0'; k++) {
            if (tab[j][k] != '.' && tab[j][k] != 'o') {
                write(2, "ERREUR\n", 7);
                exit(84);
            }
        }
    }
    return 1;
}
int **convertir_map(char **tab){
    int lignes = avoir_nbr(tab[0]);
    int colones = my_strlen(tab[1]);
    int **map = malloc(lignes * sizeof(int *));
    for (int i = 0; i < lignes; i++){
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
int **calculer_dp(int **map, int lignes, int colonnes, int *max, int *max_i, int *max_j){
    int **dp = malloc(lignes * sizeof(int *));
    for (int i = 0; i < lignes; i++){
        dp[i] = malloc(colonnes * sizeof(int));
    }    
    *max = 0;
    *max_i = 0;
    *max_j = 0;
    
    for (int j = 0; j < colonnes; j++) {
        dp[0][j] = map[0][j];
        if (dp[0][j] > *max) {
            *max = dp[0][j];
            *max_i = 0;
            *max_j = j;
        }
    }

    for (int i = 1; i < lignes; i++) {
        dp[i][0] = map[i][0];
        if (dp[i][0] > *max) {
            *max = dp[i][0];
            *max_i = i;
            *max_j = 0;
        }
    }

    for (int i = 1; i < lignes; i++) {
        for (int j = 1; j < colonnes; j++) {
            if (map[i][j] == 0) {
                dp[i][j] = 0;
            } else {
                int a = dp[i-1][j];
                int b = dp[i][j-1];
                int c = dp[i-1][j-1];
                dp[i][j] = 1 + (a < b ? (a < c ? a : c) : (b < c ? b : c));
            }

            if (dp[i][j] > *max) {
                *max = dp[i][j];
                *max_i = i;
                *max_j = j;
            }
        }
    }

    return dp;
}
void dessiner_carre(char **tab, int max, int max_i, int max_j)
{
    for (int i = max_i; i > max_i - max; i--) {
        for (int j = max_j; j > max_j - max; j--) {
            tab[i + 1][j] = 'x';
        }
    }
}
void afficher_map(char **tab)
{
    int i = 1;
    while (tab[i] != NULL) {
        write(1, tab[i], my_strlen(tab[i]));
        write(1, "\n", 1);
        i++;
    }
}
int main(int ac, char **av)
{
    if (ac != 2)
        return 84;

    int size = taille_fichier(av[1]);
    char *buffer = read_file(av[1], size);
    char **tab = split_lines(buffer);

    if (!map_valide(tab))
        return 84;

    int lignes = avoir_nbr(tab[0]);
    int colonnes = my_strlen(tab[1]);

    int **map = convertir_map(tab);

    int max, max_i, max_j;
    calculer_dp(map, lignes, colonnes, &max, &max_i, &max_j);

    dessiner_carre(tab, max, max_i, max_j);
    afficher_map(tab);

    return 0;
}