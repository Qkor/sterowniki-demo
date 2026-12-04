### Demo działania mutexów w module kernela. 

folder driver_with_mutex zawiera moduł tworzący urządzenie znakowe /dev/demo_mutex. Zapis do tego urządzenia inkrementuje licznik, odczyt zwraca jego wartość.

folder driver_without_mutex zawiera dokładnie taki sam moduł z jedną różnicą, że usunięty został mutex chroniący zapis i odczyt do licznika.

folder test zawiera program tworzący 4 procesy piszące równolegle w pętli po 10000 razy do /dev/demo_mutex

skrypt run.sh kompiluje wszystko następnie dla obu modułów: dodaje sterownik, uruchamia test, odczytuje licznik i usuwa sterownik. dla sterownika z mutexem odczytanie /dev/demo_mutex zwraca poprawnie 40000, dla sterownika bez mutexa zwraca mniejszą liczbę, co ilustruje, że doszło do wyścigu (race condition).