# FR2 - Espansione DLL 2.8.9

**[Download the latest expansion](https://github.com/danilo199362/espansione-ford-racing-2/releases/latest)** · [All releases](https://github.com/danilo199362/espansione-ford-racing-2/releases)

For a new installation, download the latest [public patch](https://github.com/danilo199362/mod-ford-racing-2/releases/latest) first. If you want the extra cars, tracks and modes, also download the latest [expansion](https://github.com/danilo199362/espansione-ford-racing-2/releases/latest). Use the same versions on every LAN PC.

Each release includes an English installer under **Assets**. To rebuild that exact version, extract its **Source code (zip)** and run `.\Compila.ps1 -Verifica` from the extracted folder in PowerShell. See [the build requirements](INSTALL_EN.txt) and [reference checksums](Riferimento.sha256). For a modified build, use `-Sviluppo`.

[English installation guide for both packages](INSTALL_EN.txt) · [License](LICENSE.txt)

Aggiunge auto, piste e modalità a Ford Racing 2 PC 2004. Per installarla servono la patch DLL 25.2 o 25.3 e i dati locali di Ford Racing 3. La gestione LAN resta nella patch.

## Novità della 2.8.9

Le 18 scie del Turbo sono lunghe il doppio e si muovono a velocità
doppia rispetto alla 2.8.8. Lo spessore resta invariato. Il centro
della strada rimane libero in singolo, in LAN e a schermo suddiviso.
La spinta, la durata del Turbo e la calibrazione delle auto restano
invariate. Usa la 2.8.9 su tutti i PC della partita LAN.

## Novità della 2.8.8

Per confrontare i due punti di Giappone C su due copie separate del gioco, esegui il controllo geometrico in sola lettura. Il test esamina i limiti delle chiome, la visibilità orizzontale e le due facce delle foglie. Il controllo visivo in gara resta necessario.

~~~powershell
python -B .\Verifica-alberi-288.py "D:\FR2-2.8.7" "D:\FR2-2.8.8"
~~~


[Confronto per modello e metodo di calcolo](Calibrazione-2.8.7.md)

Sui tratti asciutti di cinque circuiti stradali importati sparisce la
scia d'acqua artificiale in entrambi i sensi. I guadi restano bagnati.
Su Giappone C sono corretti i limiti di visibilità delle chiome in due
zone e le foglie sono visibili anche dal lato opposto. Nessuna nuova
texture. La calibrazione dei veicoli e l'aderenza restano invariate.
Usa la 2.8.9 su tutti i PC della partita LAN.

Dalla versione 2.8.7

Calibrazione individuale di 22 auto importate fra Classiche, Moderne,
Prestazioni e Fuoristrada. La 2.8.7 usa i dati di FR3 per distinguere i
modelli e i valori della rispettiva classe FR2 per limitarne le prestazioni.
Le auto originali, Model A e Model T conservano il comportamento precedente.
Rimuovi l'espansione precedente con il suo installer e installa la 2.8.9
su tutti i PC della partita LAN. Conserva una copia di Expansion.ini.

Dalla versione 2.8.6

Le 18 scie del Turbo hanno spessore doppio rispetto alla 2.8.5.
Durata, posizione, trasparenza e spinta rimangono invariate.
Su City Highway, in entrambi i sensi, i pali e le luci restano visibili
a distanza maggiore. Anche i due pali che ne erano privi hanno ora
un alone luminoso. Installa la stessa versione su tutti i PC in LAN.

Dalla versione 2.8.5

Colonial Run e Asuka Battle, tutti i tracciati nei due sensi.
La visibilità dello scenario ora tiene conto delle dimensioni degli oggetti.
Le file di alberi con origine distante sono associate a settori più vicini.
Il calcolo avviene sulla copia locale di ogni giocatore, anche in LAN.
Rimuovi l'espansione precedente con il suo installer e aggiorna tutti i PC.

Dalla versione 2.8.4

Le 18 scie del Turbo hanno spessore doppio. Posizioni e durata sono invariate.
Solo sui tracciati importati, FR2 usa per ogni ruota i valori originali
di attrito e resistenza di FR3. L'installer crea FR2Mod/Terrain284.dat
da DATA/ASCII/SURFACE.DAT, TRACKS.DAT e dai materiali locali del 3.
Non usa i profili Guida. Il motore fisico e gli pneumatici restano quelli
di FR2 con la taratura dell'espansione. In LAN aggiorna tutti i PC.
Per aggiornare rimuovi la vecchia espansione con il suo installer.

Dalla versione 2.8.3

Con il Turbo attivo, 18 scie si muovono verso i quattro bordi della
visuale. Il centro della strada resta libero. L'effetto si attenua
vicino agli strumenti e funziona separatamente per ogni giocatore
a schermo diviso. Spinta e durata restano invariate.

Dalla versione 2.8.2

A Logging Company, in entrambi i sensi, la simulazione genera il 40%
di fiocchi in più. Ogni fiocco è più grande del 12%. Anche in schermo
diviso la nevicata è più fitta. La velocità di caduta, la trasparenza
e l'aderenza restano invariate.

Dalla versione 2.8.1

Con il Turbo attivo le scie laterali passano da 4 a 12 per lato.
Le nuove scie partono in momenti diversi nella stessa fascia della visuale.
Spinta e durata del Turbo restano invariate. In schermo diviso ciascun
pilota vede le scie solo quando usa il proprio Turbo.

Dalla versione 2.8

Su Logging Company ora nevica in entrambi i sensi. La configurazione
originale di FR3 prevede la neve per ALASBF e ALASBR. La DLL ricrea la
nevicata con fiocchi che scendono anche da fermi e seguono la prospettiva
della visuale di ciascun pilota. La simulazione non modifica l'aderenza,
la fisica o il meteo degli altri percorsi.

Dalla versione 2.7

Su City Highway gli aloni dei 240 punti luce ora sono visibili anche
arrivando dal lato opposto. La modalità inversa può usare lo stesso
scenario del percorso normale. La 2.7 aggiunge solo le facce posteriori
degli aloni in entrambi gli scenari, mantenendo le facce anteriori, i
colori e le posizioni della 2.6.3.

Dalla versione 2.6.3

Su City Highway le 240 luci in ciascun senso di marcia usano lo
stesso gruppo di visibilità dei pali. Questo evita il controllo aggiuntivo
che poteva nascondere le luci di un intero settore. La distanza massima
resta di 495 metri. Nessuna modifica alle texture o alle prestazioni delle auto.

Dalla versione 2.6.2

Nella visuale con lo specchietto la Convertible del 1946, la Ranchero GT
del 1972 e la Fairlane GT del 1966 usano il tachimetro tondo di FR2 con
la marcia a destra. Il fondo scala di 280 km/h o 160 mph copre la velocità
teorica calcolata in ultima marcia al limitatore, circa 245,5 km/h senza
Turbo. Il contagiri esterno e le prestazioni restano quelli della 2.6.1.

Sulle 24 auto importate la zona rossa comincia al limite del motore
e il quadrante prosegue per altri 1.000 giri. Le Classiche importate
usano il centro azzurro della lancetta. I quadranti da 5.000 giri per
Model T e Model A vengono generati dai file locali di FR2. Sono rimasti
invariati gli strumenti delle auto originali, le cambiate e la fisica.

Sulla RS200 del 1985 (Fuoristrada) la 2.4 rimuove il secondo pilota e
il volante della Ford EX rimasti nel modello da vicino e a media distanza.
Restano il pilota della RS200 e il casco adattato. Le altre auto e
i parametri di guida della 2.3 rimangono invariati.

La 2.3 modifica solo lo sterzo delle 24 vetture importate. Il ritorno al
centro segue la categoria FR2. Lo sterzo entra più gradualmente su 23
auto. La F1 del 1948 conserva la velocità di sterzata già più bassa.
L'angolo massimo si riduce progressivamente in velocità in base al passo.
Motori, rapporti, gomme, freni e sospensioni restano quelli della 2.2.

Se usi già la patch 25.2 o 25.3, mantienila. Salva Expansion.ini, rimuovi la
vecchia espansione con il suo installer e installa la 2.8.9. Ripristina
le preferenze e usa la stessa versione su tutti i PC in LAN.

## Funzioni già disponibili nella 2.2

In Staffetta scegli i giri nelle opzioni di gara. In LAN decide l'host. Con un solo giro non avviene alcun cambio. Dal quarto giro si alternano i due veicoli di riserva già caricati per ogni pilota.

Le 24 auto importate usano il gruppo sospensioni della 2.1.1 per correggere i rimbalzi in griglia. Restano le carreggiate, la distribuzione delle masse della 2.1.3. La prova in pista della Capri su FLORA resta da confermare.

La Capri Mk I RS2600 conserva i rapporti e la curva di coppia. A pieno
acceleratore il cambio automatico ora consente la scalata quando il regime
previsto nella marcia inferiore scende sotto 4250 giri/min. Rimangono
500 giri/min di margine rispetto al passaggio alla marcia superiore.

In Staffetta, in singolo, a schermo diviso e in LAN, le riserve vengono
sorteggiate nella classe scelta. A ogni cambio si usano modelli distinti
quando possibile. Ogni pilota evita di ripetere la sua auto iniziale se
ci sono almeno tre modelli. Con due modelli si alternano le due auto.
Il limite di 11 modelli complessivi, incluse le auto iniziali, mantiene
il carico entro il massimo precedente. Usa la 2.8.9 su tutti i PC in LAN.

Come la 2.1.2, questa versione usa la distribuzione dei pesi, la frenata e le curve di tenuta laterale di FR3 per le 24 auto importate. Conserva motori, rapporti, masse totali, resistenza aerodinamica e trazione longitudinale della 2.1.1. La ripartizione dei carichi e le sospensioni possono comunque influenzare la partenza e l’uscita dalle curve.

Se hai una patch precedente alla 25.2, dopo la rimozione della vecchia espansione aggiorna la patch alla 25.2 o 25.3 della stessa edizione.

L'installer pronto all'uso è `Installa-FR2-Espansione-DLL-2.8.9.exe`. Per installazione, rimozione e aggiornamento leggi [LEGGIMI.txt](LEGGIMI.txt). Per la compilazione non servono i giochi. La procedura non installa nulla nelle loro cartelle e lascia intatto `fr2.exe`.

## Verifica della neve

La compilazione include testSnow28.c per entrambe le direzioni, auto
ferma e in movimento, visuale singola e schermo suddiviso. Per controllare
anche il caricamento e la selezione del circuito con il file originale
del 2004, esegui il test in sola lettura con Unicorn e Keystone.

~~~powershell
python -B .\Sorgenti\verify83.py "D:\Ford Racing 2\fr2.exe"
~~~

Per la verifica visiva prova Logging Company all'avvio e lungo il primo
rettilineo, poi ripeti in senso inverso. Passa a Oil Refinery e controlla
che la nevicata scompaia.

## Verifica dei contagiri

[Tabella per modello](Contagiri-2.6.2.csv). La Capri Mk I e la Convertible del
1946 hanno un limite di 5.000 giri e una scala da 6.000 come in FR3.

~~~powershell
python -B .\Verifica-contagiri.py "D:\FR2-2.6.1" "D:\FR2-2.8.6" "D:\FR3"
~~~

## Verifica di City Highway

Il controllo confronta due installazioni, verifica le facce anteriori e posteriori, le distanze e le posizioni
delle luci e controlla che gli altri percorsi e le vetture siano invariati.

~~~powershell
python -B .\Verifica-City.py "D:\FR2-2.6.3" "D:\FR2-2.8.6"
~~~

## Verifica della RS200

Per confrontare i modelli installati puoi eseguire il controllo seguente.

```powershell
python -B .\Verifica-RS200.py "D:\FR2-2.3" "D:\FR2-2.4"
```

## Verifica dello sterzo

Con due copie separate del gioco puoi confrontare le curve della 2.2 e della 2.8.9. Il controllo legge i file installati senza avviare il gioco. Verifica gli angoli, la risposta ai comandi e il ritorno al centro. Confronta anche i file della fisica e dei motori.

```powershell
python -B .\Verifica-sterzo.py "D:\FR2-2.2" "D:\FR2-2.8.6"
```

## Verifica dell'assetto

[Rapporto 2.1.2 per le 24 auto](Verifica-2.1.2.csv). Il confronto copre i 118 rapporti di marcia, i parametri del motore, la massa complessiva e le tabelle degli pneumatici. Per ripetere i controlli con due installazioni della stessa edizione, esegui da questa cartella con Python 3.12

```powershell
python -B .\Verifica-assetto.py "D:\FR2-2.1.1" "D:\FR2-2.8.6" "D:\FR3"
```

La velocità a pari giri e la forza motrice per chilo sono confronti teorici. Il controllo non misura i tempi di accelerazione su pista.

## Verifica delle dimensioni

[Misure per le 24 auto](Misure-2.1.1.csv) confronta la 2.1, FR3 e la 2.1.1. Passo, carreggiate e dimensioni delle carrozzerie nella 2.8.9 sono quelli della 2.1.1. Le misure in metri sono ricavate dalla carrozzeria al dettaglio massimo, inclusi i gruppi ottici spenti. Passo e carreggiate sono misurati tra i centri dei mozzi. L’altezza indica l’ingombro verticale della scocca, esclusa la distanza da terra. Sono misure dei modelli di gioco.

## Ricompilare e confrontare

Usa Windows x64, PowerShell 5.1 o successivo, .NET Framework 4.8 e Python 3.12 x64 con il launcher `py`. Estrai la cartella completa, apri PowerShell al suo interno ed esegui

```powershell
.\Compila.ps1 -Verifica
```

Al primo avvio lo script crea un ambiente Python in `%LOCALAPPDATA%\FR2-Build\DLL251-Python312`. Usa pip per installare le versioni elencate in `Sorgenti/requirements.txt`, incluso Zig. Occorre accesso a Internet per scaricare le dipendenze. Con un ambiente Python già preparato puoi saltare pip e lavorare offline

```powershell
.\Compila.ps1 -Python "C:\Percorso\python.exe" -Verifica
```

La procedura compila in una cartella temporanea usando `Sorgenti` e `Prepara-manuale.py`, esegue i test e confronta tutti i risultati con [Riferimento.sha256](Riferimento.sha256). Solo dopo la verifica scrive gli eseguibili e la cartella DLL in `dist`. I file già distribuiti restano intatti. Una verifica fallita può lasciare visibili i risultati di un'esecuzione precedente. Per provare modifiche locali usa `.\Compila.ps1 -Sviluppo`, che scrive in `dist-dev` e segnala le differenze.

Per confrontare gli installer anche manualmente

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath '.\Installa-FR2-Espansione-DLL-2.8.9.exe', '.\dist\Installa-FR2-Espansione-DLL-2.8.9.exe'
```

SHA-256 dell'installer di riferimento

```text
667b77a066de99c02316a62b8dbf596c363fec36ede36ea0cbd9c7613ee0879c
```

## Riproducibilità

Ambiente di riferimento con Python 3.12.8 x64, Zig 0.17.1 e csc.exe 14.8.10001.0 di .NET Framework. Versioni diverse possono dare impronte diverse. Mantieni `.gitattributes` nel repository per conservare i byte originali anche nei file di testo.

Il compilatore genera ogni volta una data e un identificativo del modulo. Lo script release_meta.py azzera la data e calcola l'identificativo dai contenuti appena compilati. Le date dei file compressi sono fisse. La verifica confronta l'intero risultato con le impronte di questa revisione.

## Sorgenti e dati di partenza

- `Sorgenti/Package.cs` e gli altri file C# generano il convertitore e l'installer. `events.c` e le intestazioni contengono la logica dell'espansione.
- `Sorgenti/Patch251` contiene una copia dei soli sorgenti e dati di base necessari alla compilazione e ai test. L'installer non distribuisce i plugin della patch.
- LocalAssets.cs verifica gli input e i risultati delle 790 trasformazioni mediante le impronte di manifest.txt. Generazione contiene le regole per i modelli, gli effetti e i percorsi. I file sono prodotti in una cartella temporanea dai dati locali di FR2 e FR3. Alla fine vengono applicate le correzioni della 2.8.9. Conserva FR2-Backup-Expansion per la disinstallazione.
- L'installer include un interprete Python temporaneo per eseguire le regole senza installare Python sul PC. archive.py estrae i componenti necessari dalla [distribuzione ufficiale CPython 3.12.8 x64](https://www.python.org/ftp/python/3.12.8/python-3.12.8-embed-amd64.zip) verificata tramite SHA-256. [Licenza Python](Sorgenti/vendor/PYTHON-LICENSE.txt). Per ricompilare servono i prerequisiti sopra indicati.

[Note tecniche e test](Sorgenti/README.txt) · [Impronte del pacchetto](SHA256.txt)

## Licenza del progetto

La [licenza](LICENSE.txt) permette di usare, modificare e ridistribuire il codice del progetto e le relative build. Conserva licenza e crediti. Se distribuisci una versione modificata, indica chiaramente che è una versione modificata non ufficiale sia nella pagina di distribuzione sia nel pacchetto e descrivi brevemente le modifiche.

Le autorizzazioni riguardano i contributi originali del progetto. I diritti sui giochi e sui materiali di terzi restano ai rispettivi titolari.
