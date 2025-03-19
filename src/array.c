#include <ncurses.h>

// fonctions pour manipuler des tableaux/matrices.

void print_arrayw(int length, char array[length]) {
  // affiche un tableau de caractères
  for (int i = 0; i < length; i++) {
    printw("%c ", array[i]);
  }
  printw("\n");
}

void print_matrixw(int xlength, int ylength, char matrix[xlength][ylength]) {
  // affiche une matrice de caractères
  for (int i = 0; i < xlength; i++) {
    print_arrayw(ylength, matrix[i]);
  }
}

void print_game(int xlength, int ylength, char print_matrix[xlength][ylength]) {
  for (int i = 0; i < xlength; i++) {
    for (int j = 0; j < ylength; j++) {
      switch (print_matrix[i][j]) {
      case 'X':
        printw("%ls", L"🐔"); 
        break;
      case 'o':
        printw("%ls", L"🗿"); 
        break;
      case '|':
        printw("%ls", L"🌳"); 
        break;
      case '#':
        printw("%ls", L"🌱"); 
        break;
      case '~':
        printw("%ls", L"🟦"); 
        break;
      case 'u':
        printw("%ls", L"🌸"); 
        break;
      case 'v':
        printw("%ls", L"🚘"); 
        break;
      case 't':
        printw("%ls", L"🚃"); 
        break;
      case 'b':
        printw("%ls", L"🟫"); 
        break;
      case '-':
        printw("%ls", L"⬛"); 
        break;
      case '=':
        printw("%ls", L"🔲"); 
        break;
      default:
        printw("  "); 
      }
    }
    printw("\n");
  }
  refresh();
}

void print_array(int length, char array[length]) {
  // affiche un tableau de caractères
  for (int i = 0; i < length; i++) {
    printf("%c ", array[i]);
  }
  printf("\n");
}

void print_matrix(int xlength, int ylength, char matrix[xlength][ylength]) {
  // affiche une matrice de caractères
  for (int i = 0; i < xlength; i++) {
    print_array(ylength, matrix[i]);
  }
}

void print_array_digits(int length, char array[length]) {
  // affiche un tableau de nombres
  for (int i = 0; i < length; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");
}

void copy_array(int length, char array1[length], char array2[length]) {
  // copie l'array1 dans l'array2
  for (int i = 0; i < length; i++) {
    array2[i] = array1[i];
  }
}

int is_equal(char array1[], char array2[], int length) {
  // compare deux tableaux de caractères
  for (int i = 0; i < length; i++) {
    if (array1[i] != array2[i]) {
      return 0;
    }
  }
  return 1;
}
