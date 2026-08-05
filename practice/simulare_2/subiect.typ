#set page(paper: "a4", margin: (x: 2cm, y: 2.5cm))
#set text(font: "Linux Libertine", size: 11pt, lang: "ro")
#set par(justify: true)

Creați o aplicație cu interfață grafică pentru o firmă de închirieri auto. O mașină are un *număr de înmatriculare* (unic, de ex: CJ01ABC), o *marcă*, un *an de fabricație*, un *preț pe zi* și un atribut care specifică starea de închiriere (True pentru închiriată, False pentru disponibilă).
Mașinile sunt salvate în fișierul `masini.txt`. Fiecare mașină este salvată pe o linie separată, atributele sunt separate cu ",":
`<numar_inmatriculare>,<marca>,<an>,<pret>,<stare>`
Exemplu: `CJ01ABC,Toyota,2015,150.5,False`

Creați manual un fișier și adăugați cel puțin 10 mașini.
Aplicația trebuie să permită următoarele:

+ *Vizualizarea tuturor mașinilor* într-un `QTableWidget`. Tabelul va avea coloane explicite pentru fiecare atribut (Număr, Marcă, An, Preț, Stare). Când pornim aplicația, tabelul să fie populat cu datele citite din fișier.
+ *Evidențierea vizuală*. Fiecare rând din `QTableWidget` care reprezintă o mașină deja închiriată (`True`) să aibă fundalul colorat în gri (sau altă culoare distinctă pentru indisponibilitate), iar cele disponibile să rămână cu fundalul implicit/alb.
+ *Returnare mașină*. Utilizatorul selectează un rând din tabel și apasă butonul "Returnare Mașină". Dacă mașina este închiriată (`True`), i se va schimba starea în disponibilă (`False`), se va actualiza fișierul pe disc și se va actualiza culoarea rândului în tabel. Dacă mașina era deja disponibilă, va apărea într-un `QMessageBox` un mesaj de eroare corespunzător.
+ *Filtrare după marcă*. Aplicația să permită filtrarea datelor (în loc de sortare). Va exista un câmp de text (`QLineEdit`) și un buton "Filtrează". La apăsarea butonului, tabelul va afișa DOAR mașinile a căror marcă se potrivește (exact sau parțial) cu textul introdus. Un alt buton "Arată toate" va readuce tabelul la afișarea completă inițială.

*Nota:*
a) din oficiu - 1 pct
b) arhitectură stratificată - 1 pct
c) specificare și testare toate metodele - 1.5 pct
d) funcționalitatea 1 - 2.5 pct
e) funcționalitatea 2 - 1 pct
f) funcționalitatea 3 - 2 pct
g) funcționalitatea 4 - 1 pct

*Obs.* Pentru o aplicație cu interfață tip consolă se iau doar jumătate din punctele de la d), e), f), g).
Dacă datele nu sunt citite din fișier se scad 0.5 puncte la fiecare funcționalitate.
Punctele pe arhitectură, teste și specificații se dau proporțional cu câte funcționalități sunt implementate corect.
Nu se pot folosi proiecte existente (trebuie pornit de la 0), se poate folosi QAssistant.
Timp de lucru: 1.40 min.

#v(1em)
*Barem*
#align(center)[
  #table(
    columns: (auto, auto, auto, auto, auto, auto, auto, auto, auto),
    align: center + horizon,
    [*Punctaj funcționalități*], [2.00], [2.40], [2.50], [3.00], [4.00], [5.00], [6.00], [6.50],
    [*Punctaj maxim teste, specificații, arhitectura*], [0.77], [0.92], [0.96], [1.15], [1.54], [1.92], [2.31], [2.50],
    [*Nota finală maximă*], [3.80], [4.40], [4.50], [5.20], [6.60], [8.00], [9.40], [10.00],
  )
]

#v(1em)
*Nota*
#align(center)[
  #table(
    columns: (auto, auto, auto, auto, auto, auto, auto),
    align: center + horizon,
    [*Oficiu*],
    [*F1 (max 2.5)*],
    [*F2 (max 1)*],
    [*F3 (max 2)*],
    [*F4 (max 1)*],
    [*Teste, specificații, arhitectura*],
    [*Nota*],

    [1], [], [], [], [], [], [],
  )
]
