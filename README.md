Task 1:
    * readSatellite():
        - se citeste frecventa si numele fiecarui satelit, apoi se aloca memorie
        - fiecare satelit este inserat intr-un heap
    * createBinaryTree():
        - cat timp heap-ul nu este gol, se extrag primii 2 sateliti
        - se creaza un nou satelit, cu frecventa si numele obtinute
          din cei 2 sateliti extrasi
        - satelitii extrasi devin copii noului satelit
        - daca heap-ul nu este gol, satelitul nou este inserat in acesta
        - satelitul nou devine radacina
    * printTree():
        - pentru a afisa satelitii pe niveluri, se va folosi o coada
        - se adauga radacina in coada
        - cat timp coada nu este vida, se extrag sateliti
        - numarul de sateliti de pe nivelul curent este dat de numarul
          de elemente din coada la momentul actual
        - se extrag satelitii de pe nivelul curent si se afiseaza
        - eventualii fii ai acestora sunt inserati in coada

Task 2:
    * decodeMessage():
        - se citeste mesajul criptat
        - se parcurge mesajul, caracter cu caracter
        - se cauta frunze in arbore, parcurgand arborele conform cerintei:
          daca caracterul e 0, se cauta la stanga
          daca caracterul e 1, se cauta la dreapta
        - cand este gasita o frunza, se afiseaza si continua cautarea
        - daca ultimul satelit gasit in mesaj nu este frunza, nu este afisat

Task 3:
    * searchTree():
        - pentru fiecare satelit citit, se declara un vector auxiliar
          pentru drum de tip char
        - se cauta in arbore binar in mod recursiv
        - daca satelitul este gasit intr-un anumit apel, se returneaza 1 si
          se marcheaza cu NULL finalul sirului
        - daca mergem la stanga, adaugam 0, analog pentru dreapta
        - dupa ce satelitul a fost gasit, se afiseaza sirul auxiliar

Task 4:
    * findSatellite():
        - functie pentru cautare in lista de sateliti cititi din input
    * repairSatellite():
        - numele satelitilor cititi sunt retinuti intr-un vector de cuvinte
        - se foloseste functia findCommonAncestor() pentru cautarea parintelui comun
    * findCommonAncestor():
        - se calculeaza in mod recursiv numarul de sateliti gasiti
        - se cauta la stanga si la dreapta
        - se verifica daca satelitul curent se afla in vectorul de cuvinte
        - se calculeaza totalul ca fiind numarul de sateliti din partea stanga
          + numarul de sateliti din partea dreapta + satelitul curent
        - daca totalul este egal cu numarul de sateliti cititi din input,
          se retine satelitul curent intr-o variabila si se afiseaza