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

int avoir_nbr(char *str)
{
    int nb = 0;
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] < '0' || str[i] > '9') {
            return -1;
        }
        nb = nb * 10 + (str[i] - '0');
        i++;
    }
    return nb;
}

int my_strlen(char *str)
{
    int i = 0;

    while (str[i] != '\0') {
        i++;
    }
    return i;
}