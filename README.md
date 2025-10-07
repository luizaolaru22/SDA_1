 Aceasta tema vizeaza implementarea unui sistem de gestionare a istoricului de navigare al unui browser web care permite deschiderea mai multor taburi simultan. 

 Pentru implementarea temei am folosit urmatoarele structuri de date:
    Structura page: reprezinta o pagina web si contine:
        id - un identificator unic pentru pagina
        url - un sir de caractere reprezentand url-ul paginii
        description - un sir de caractere alocat dinamic pentru descrierea paginii
    
    Structura stack_nod: contine un pointer catre o pagina si un pointer catre urmatorul nod

    Structura stack: contine un pointer catre varful stivei

    Structura tab: reprezinta un tab din browser si contine:
        id - un identificator unic pentru tab
        currentPage - pointer catre pagina curenta deschisa in tab
        backwardStack - o stiva pentru paginile din istoricul inapoi
        forwardStack - o stiva pentru paginile din istoricul inainte

    Structura tab_nod: contine un poi nter catre un tab si pointeri catre nodurile prev si next

    Structura tabsList: contine un pointer catre nodul santinela al listei

    Structura browser : reprezinta browserul web si contine:
        current - pointer catre tabul curent deschis
        list - lista de taburi deschise

 Aceasta tema include urmatoarele functionalitati de implementare:

 1 Gestionarea taburilor:
    NEW_TAB - creeaza un nou tab la sfarsitul listei si il seteaza ca tab curent
    CLOSE - inchide tabul curent si seteaza tabul din stanga ca tab curent
    OPEN - deschide tabul cu id-ul specificat si il seteaza ca tab curent
    NEXT - deschide tabul urmator in lista si il seteaza ca tab curent
    PREV - deschide tabul anterior in lista si il seteaza ca tab curent

2 Navigarea in cadrul unui tab:
    PAGE - deschide pagina cu id-ul specificat in tabul curent
    BACKWARD - navigheaza la pagina anterioara din istoricul tabului curent
    FORWARD - navigheaza la pagina urmatoare din istoricul tabului curent

3 Afisarea informatiilor:
    PRINT - afiseaza id-uurile tuturor taburilor deschise si descrierea paginii curente
    PRINT_HISTORY - afiseaza istoricul de navigare pentru tabul specificat

Detalii de implementare
    Initializarea browserului: browserul este initializat cu un singur tab al carui id = 0 care deschide pagina implicita. Pagina implicita are id-ul = 0, url-ul "https://acs.pub.ro/" si descrierea "Computer Science".

    Gestionarea memoriei: am implementat functii specifice pentru eliberarea memoriei pentru fiecare componenta, eliberarea memoriai pentru stive, eliberarea memoriei pentru pagini, eliberarea memoriei pentru taburi si nodurile listei de taburi, eliberarea completa a memoriei browserului.

    Implementarea stivelor: stivele pentru istoricul de navigare sunt implementate ca liste simplu inlantuite unde operatiile de push si pop sunt realizare la inceputul listei pentru eficienta.