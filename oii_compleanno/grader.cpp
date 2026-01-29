#include <stdio.h>

static int click = 0;
static long long int emoji = 0;
static long long int clipboard = 0;

#include"compleanno.cpp"

void aggiungi() {
    click += 1;
    emoji += 1;
}

void copia() {
    click += 2;
    clipboard = emoji;
}

void incolla() {
    if (clipboard == 0) {
        fprintf(stderr, "Attenzione: non ha senso chiamare 'incolla' senza aver prima chiamato 'copia'.\n");
    }

    click += 1;
    emoji += clipboard;
}

int main() {
    long long int N;
    scanf("%lld", &N);

    auguri(N);

    if (emoji != N) {
        fprintf(stderr, "Attenzione: il messaggio costruito ha %lld emoji invece che %lld.\n", emoji, N);
    }

    printf("%d\n", click);
}
