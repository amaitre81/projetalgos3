NAME = setting_up #nom de l'objet compilé
SRC = projet.c fonction.c	#nom des fichiers

CFLAGS = -Wall -Wextra -Werror  #option de compilation

$(NAME): $(SRC)   #compile le programe
	gcc $(SRC) -o $(NAME) $(CFLAGS)  

all: $(NAME)  

clean:				#supprime les fichier .o
	rm -f *.o

fclean: clean		#supprime aussi l'executable final
	rm -f $(NAME)

re: fclean all		#supprime tous et recompile
