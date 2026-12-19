Ford Racing 2 / Espansione DLL 2.1 per Patch 25.1

L'installer contiene solo il modulo FR2Mod/FR2X82.dll come codice
aggiuntivo del gioco. Non distribuisce né installa i plugin della patch.
La 25.1 espone host251.h. L'espansione registra catalogo, eventi,
layout aggiuntivo, piste e modalità. Per ciascun modello visibile,
visual200.h gestisce il dettaglio delle importazioni e chiede alla
patch la posa da disegnare. Il modulo LAN è lo stesso con e senza 2.1.

La copia in Patch251 contiene i file condivisi necessari per compilare
in autonomia. Per una build diretta di sviluppo puoi impostare
FR2_PATCH251_SRC sulla cartella Sorgenti della patch 25.1.
Per una prova isolata Compila.ps1 usa sempre la copia inclusa.
Non occorre il gioco per compilare. Il file
build.py genera in una cartella temporanea anche due librerie di test
della LAN che non entrano nella distribuzione. testVisual200.c esercita
l'interfaccia e il filtro con un registro simulato. layer.py controlla
la composizione a quattro indirizzi. L'installer verifica l'identità
dei file della patch prima e dopo l'operazione.

MODIFICHE DELLA 1.50

Dalla 1.49 cambiano FR2X82.dll, FR2Mod21.asi e il manifesto.
menu150.py conserva l'identificatore del percorso confermato fino
al ritorno alla selezione. Recupera i pulsanti dalla schermata nuova
e verifica la scheda nella tabella dei tracciati visibili prima di
richiamare la selezione del gioco. Il caricamento della gara e il
cambio di modalità annullano il ripristino. check150.py viene eseguito
da verify83.py con fr2.exe del 2004. Per la frenata aggiunta a Harbour
Side inverso vedi ENG_AR149 in pacific141.h e SIMULAZIONI.txt.

MODIFICHE PRECEDENTI DELLA 1.49

L'aggiornamento dalla 1.48 modifica FR2X82.dll, il manifesto e tre
file per ciascuna variante ENGAF ed ENGAR. Harbour149.cs controlla
le impronte dei dati, ricentra gli oggetti nel database 3DOBJDB.BIN,
aggiorna i volumi in 3dobjs.xbx e compensa lo spostamento nei vertici
di 3dobjsp.xbx. Le trasformazioni sono applicate in preparazione su
copie temporanee, sia in aggiornamento sia in installazione pulita.
L'installer conserva i dati di ripristino e verifica il risultato.

Il profilo ENGAF in pacific141.h distingue i due sensi tramite il
verso del percorso con 225 punti. In senso normale usa la chiusura
della linea per la prima frenata, come JAPCF normale. Le coordinate
negative in avvicinamento al traguardo valgono solo su questi due
profili. I 60 m di anticipo sono attivi solo se la velocità supera
la soglia di avvicinamento.

La 1.48 riconosce anche JAPAF normale (308 punti) ed ENGCF normale
(228 punti). Aggiunge una zona per ciascuna pista e altre quattro su
ENGBF, una in senso normale e tre in senso inverso. La selezione del
verso avviene al caricamento. I parametri sono in pacific141.h.

La 1.47 riconosce JAPCF inverso con 256 punti tramite JAP_CR147.
Le cinque nuove zone usano distanze crescenti dopo l'inversione e
terminano prima del traguardo. La chiusura della linea resta disattivata
per JAPCF inverso.

L'evento 30 inizializza pacific141.h
dopo l'inversione della traiettoria. L'evento 9 verifica il controllo IA,
il posto in griglia, il contatto col terreno e il verso di marcia.
Le distanze seguenti sono misurate lungo la traiettoria in piano.

La tabella zones141 in pacific141.h specifica per ciascuna zona inizio,
punto obiettivo e rilascio in metri, velocità in km/h e due decelerazioni
in m/s². Il primo parametro di decelerazione definisce la velocità
prevista in avvicinamento. Il secondo limita la correzione per passo.
Nelle curve adiacenti si seleziona la zona dopo la proiezione sulla linea.

La 1.51 identifica ogni tracciato tramite nome, verso e numero di punti.
OVAL2F e PACCF hanno entrambi 253 punti. La tabella courses143 li
distingue anche in senso inverso. Nei primi 161 m di OVAL2F inverso,
la 1.46 ha rimosso la zona con obiettivo 105 km/h a 40 m e la logica
dedicata alla distanza dal muro. Rimane il comportamento base dei bot.
Il riepilogo F9 in Expansion-score.txt segue la diagnostica locale.

testPacific141.c copre le 61 zone a 30, 60 e 120 Hz e verifica il
rilascio, il controllo dei bot e la protezione dei giocatori.
Per la prova longitudinale con dati F9 vedere SIMULAZIONI.txt.
Package.cs riconosce i moduli pubblici e privati della 25.1 tramite SHA-256.
verifica_coppia.py controlla i file della patch richiesti dall'espansione.
I file della patch sono esclusi dal manifesto della 2.1.

La 1.4 corregge in fase di installazione il raggio al punto 300 di PACBF.
Il raggio deriva dalla circonferenza passante per i punti 299, 300 e 0
nel piano XZ. check14.py verifica la geometria e la differenza puntuale.
Package.cs applica la correzione in staging su prima installazione, copia
manuale e aggiornamento. Conserva il backup di partenza e aggiorna solo
i file necessari e il manifesto. Nella sola 1.4 le DLL erano quelle della 1.3.

La 1.2 modifica solo il parametro di verifica TRACK BASE a 44c3d8.
Il percorso caricato a +900c seleziona la soglia per le piste importate.
Il controllo nativo 43c500 rimane attivo. check12.py simula il totale
conteggiato prima del confronto e verifica i due limiti in blocchi da
256 byte, incluso il caso PACAF di 967 KB, su host e client. Il test
non esegue il rendering. Per ripetere la prova reale selezionare PACAF
in LAN, due piloti e sei bot. In DEBUG.LOG controllare TRACK BASE.

La regia introdotta nella 1.1 (HOOKS12 in layout84.py) interviene sulla scelta della
zona di ripresa e sul passaggio alla telecamera attiva. Con un percorso
importato e la regia automatica attiva, fuori dalle sequenze prestabilite,
il gioco cerca la propria telecamera CHASE nel gruppo 30003. Ogni regista
usa la propria vettura. Il codice non riscrive le zone della pista.
check11.py viene eseguito da verify83.py su quattro indirizzi di carico.
Controlla il codice x86 con oggetti simulati, senza rendering Direct3D.
Per il controllo visivo, concludere una gara e provare anche il ritiro
in Tecniche di guida. Lasciare aperti per alcuni cambi di settore i
risultati, i Record e il menu finale. Riprovare su un tracciato originale.

In layout84.py la classe effettiva dell'host (evento 198) decide la
visibilità e la selezione sul client. La classe interna 1 usata per
caricare le due storiche resta invariata. check84.py, eseguito da
verify83.py, verifica il titolo a destra, la selezione e il ritorno
alla classe su quattro indirizzi di caricamento con interfaccia simulata.

Prima della 2.1 disinstalla le espansioni precedenti. Per la nuova
installazione servono la patch 25.1 e i dati locali di FR3.

0.99 - verify83.py include check99.py per la selezione del tracciato,
le due chiamate di caricamento (con funzioni grafiche simulate), il
cursore del verso e il blocco dei comandi del client. Il test copre
entrambi i ruoli, le 26 varianti e il ritorno alle piste di serie.
check100.py verifica contatore, disegno e collisioni. testRetire100.c
verifica il ritiro delle vetture e dei fantasmi della Staffetta.

layout84.py allinea la fila a quattro modalita' e i collegamenti orizzontali.
verify83.py include check983.py per verificare in emulazione le coordinate,
il ritorno al singolo e la navigazione circolare del menu multiplayer.

Colors07.cs associa le miniature ai colori di gara. LocalAssets.cs applica
la corrispondenza solo ai file MATRIX e CARS dopo la verifica dei dati.
garage.h risolve la tinta del pilota attivo anche durante la creazione
della griglia. testCycles982.c simula pressioni consecutive e cambi di
giocatore sui 18 modelli a quattro tinte. verify83.py include check982.py
per il passaggio da una tinta alla successiva nel codice PC 2004.
I due test simulano le chiamate grafiche senza aprire il gioco.
Per verificare le quattro tinte della Sierra e della Capri nelle tre
serie di immagini di menu dopo aver installato la 2.1, esegui

    python -B verifyMenu981.py "D:\Giochi\FR2"

Compilazione su Windows x64 con Python 3.12 e .NET Framework 4.8.
Dal terminale aperto in Sorgenti

    python -m pip install -r requirements.txt
    python -B build.py

La build usa Zig per i moduli x86, esegue i test x86 inclusi e compila il pacchetto
x64 con il compilatore C# di .NET Framework. Rigenera sia le cartelle DLL
sia l'installer. Non richiede gli eseguibili dei giochi. Per la verifica
opzionale in emulazione su quattro indirizzi di caricamento

    python -B verify83.py "D:\Giochi\FR2\fr2.exe"

Per confrontare i moduli compilati con le versioni accettate
dall'installer, esegui da Sorgenti

    python -B verifica_coppia.py "..\..\FR2 - Patch DLL 25.1 pubblica"

Test di rete locali dalla cartella Sorgenti della patch 25.1

    python -B loop100.py

    python -B loop97.py
    python -B loop214.py

Il test avvia processi x86 separati con un catalogo sintetico. Verifica
due partecipanti con zero e sei bot, quattro con la stessa auto importata
e quattro colori distinti, e otto partecipanti senza bot.
loop214.py controlla l'assegnazione sulle auto originali anche invertendo
l'ordine dei piloti e simulando un colore locale errato.
testPaint98.c verifica i 24 modelli, gli abbinamenti a schermo diviso
e l'assegnazione delle texture. Per controllare anche la presenza dei file,
avvia il test compilato con argomento files dalla cartella FR2 espansa.
check98.py esercita in emulazione la tabella delle risorse e il passaggio
del descrittore al costruttore grafico, con ritorno all'auto originale.
Il formato della 0.98 richiede la stessa espansione su tutti i PC.
race/shared97.h definisce le strutture comuni. Gli indirizzi del catalogo
sono locali alle DLL del PC. Fra PC passano gli indici dei veicoli e
del tracciato, il seme della scelta, le pose e lo stato del cambio.
testRelay97.c verifica il riordino dei piloti, i timer e il riavvio.
check97.py e check91.py sono eseguiti da verify83.py. Testano i menu,
il trasferimento della selezione del tracciato e 16 attori di riserva.
Per la resa grafica e le latenze reali resta necessaria una gara su due PC.

FR2004.txt, Expansion.txt e calls.map sono differenze rispetto ai dati
della patch 25.1. layer.py genera solo gli interventi aggiuntivi.
register251.h li invia alla patch e registra le banche audio.
events.c registra il catalogo tramite l'interfaccia fornita dalla base.
Lo stesso modulo funziona con entrambe le edizioni.
Nessuna registrazione audio aggiuntiva viene fornita da questo pacchetto.

Il convertitore usa i file dei giochi soltanto all'installazione.
MenuLocal.cs, PaintLocal.cs e Generazione/generate.py generano gli asset.
LocalAssets.cs convalida i dati prima e dopo la trasformazione. Il file
manifest.txt elenca destinazione, input, hash iniziale e hash atteso.
I prefissi 0, 1 e 2 indicano FR2, FR3 e conversione intermedia.
Il file Visibility.json seleziona i campi sui quali applicare le regole
di visibilità. Le coordinate e la geometria sono lette dai file locali.
La copia di CPython in vendor è usata solo come strumento temporaneo.
Le opzioni di rete e il rendering comune restano nella patch.
Il file Config.ini appartiene alla base. La 2.1 genera Expansion.ini.
L'installer accetta le versioni distribuite della DLL 25.1 tramite SHA-256.
I moduli ricompilati con altre impronte richiedono una verifica dedicata.

Riga di comando, esempio con cartelle locali

    Installa-FR2-Espansione-DLL-2.1.exe --install "D:\FR2" "D:\FR3"
    Installa-FR2-Espansione-DLL-2.1.exe --prepare "D:\FR2" "D:\FR3" "D:\nuova"
    Installa-FR2-Espansione-DLL-2.1.exe --remove "D:\FR2"

Usare --install oppure --prepare. Codice di uscita 0 per riuscita,
1 per errore e 2 per argomenti non validi.

La 0.83 ha introdotto menu83.py per identificare i nove operandi che esprimono
indici della tabella di testo e per distinguere le auto aggiunte tramite
Event(63) nei sette controlli del garage. Il plugin calcola gli indici
al caricamento. Il codice in memoria resta specifico di FR2 PC 2004.
verify83.py riproduce la lettura errata della 0.82 e verifica la
correzione con la funzione di lettura del gioco. Simula le risposte del
garage. test83.c verifica separatamente la funzione reale con i 24 modelli.

La 0.98 usa un unico intervallo di 60 m in overtake19.h e pass39.h per
griglia, distanza di sicurezza tra bot e reinserimento in Sorpasso.
test77.c controlla la spaziatura anche a cavallo del traguardo.

opponents85.h e layout84.py estendono la lista dei candidati solo nella
scelta mista in singolo. Il sorteggio resta quello di FR2. test83.c usa
una tabella di prova locale e controlla la lista anche con TAB. check85.py
confronta il sorteggio nativo con una simulazione su 256 griglie per base.

La 0.84 aggiunge layout84.py per la griglia, il limite delle risorse e i
richiami delle miniature. screen84.h cerca nella lista delle immagini
gestite dal gioco. Non conserva riferimenti dopo il rilascio.
verify83.py comprende anche check84.py e controlla la navigazione 5x3,
le celle vuote al cambio categoria e i limiti del gestore grafico.

Balance84.cs legge balance84.csv dopo la verifica dei file generati.
Modifica esclusivamente TORQUE_MODIFIER nei blocchi X della copia
temporanea di ENGDATA.DAT. Per ripetere l'analisi di taratura usare una
copia con l'espansione 0.83 e una cartella di FR3. Esempio

    python balance84.py "D:\FR2-083" "D:\FR3"

Il comando riscrive il CSV dei coefficienti nella cartella sorgente.
L'indice di spinta e' una stima relativa basata su coppia massima,
rapporto finale, media geometrica dei primi due rapporti e masse
dichiarate. Non misura lo 0-100 e non simula gomme, attrito o aerodinamica.
I rapporti di coppia dei 26 modelli comuni con dati confrontabili sono
raggruppati per classe. La stima tiene conto della posizione del modello
nella classe FR3. Non aumenta la coppia rispetto alla 0.83. Le due
Storiche non hanno un gruppo di confronto nel gioco originale.

Bilanciamento 0.87

Balance87.cs applica balance87.csv ai soli profili X dopo Balance84.
L'installer controlla i valori precedenti e si ferma se non coincidono.
I due file di gioco richiesti per la prova di confronto devono provenire
da installazioni separate dell'espansione. Per rigenerare i dati servono
una copia 0.86 e i dati di FR3. La compilazione usa i CSV gia' pronti.

    python -B balance87.py "D:\FR2-086" "D:\FR3"
    python -B estimate87.py "D:\FR2-086" "D:\FR3" > estimate87.csv
    python -B check87.py "D:\FR2-086" "D:\FR2-087"

balance87.py scrive balance87.csv, comparison87.csv e speed27.inc.
Confronta 28 profili nativi con massa e rapporti espliciti. Verifica
curve motore e regime massimo delle 24 importate rispetto a FR3.
Le righe Xnn di comparison87.csv indicano la 0.86 e Xnn_87 la 0.87.
Le colonne first, second e third stimano la spinta per kg alla ruota.
geared_kmh e' la velocita' teorica al limitatore in ultima marcia.
ref_mph e' il riferimento del profilo usato nel gioco. clock87.inc
conserva i riferimenti precedenti per il tempo di Sorpasso.

estimate87.py confronta il tempo ideale nelle fasce 30-100, 100-160 e
160-215 km/h. Ogni 5 km/h usa la marcia con piu' spinta disponibile.
100 indica il tempo mediano delle originali della classe. Un numero
inferiore indica un tempo minore. Ignora perdite di aderenza, cambiata
e resistenze. I risultati sono stime da confrontare con la telemetria.
check87.py verifica le modifiche byte per byte ai due DAT installati.

Audio motori 0.88

Engine88.cs legge CAR_SOUND_TYPE da CARDATA.DAT, i profili da ENGSND.DAT
e le registrazioni PCM mono da SND. Controlla i 7 banchi identici e
ricompone gli altri 4 in ordine FR2 mantenendo i campioni a 22 o 44 kHz.
La tabella in Engines88.dat contiene la firma FR88 e 24 record da 296
byte. engine88.h costruisce profili separati da 0x240 byte per le sole
vetture importate. Gli effetti accessori come vento e cambio restano
quelli di FR2. I profili vengono associati nel garage, prima della fase
di caricamento dei veicoli, comprese le riserve della Staffetta.
register251.h e layer.py estendono a 226 le voci audio nella memoria di gioco.
I 20 nuovi campioni usano gli indici 206-225 e il gruppo volume motore.
Le descrizioni dei banchi 26-29 sono usate solo dal caricatore delle auto.

Verifiche opzionali da Sorgenti dopo l'installazione

    python -B check88.py "D:\FR2" "D:\FR3"
    python -B loader88.py "D:\FR2"
    python -m ziglang cc -target x86-windows-gnu -O2 -mstackrealign test88.c -luser32 -o test88.exe
    .\test88.exe "D:\FR2\FR2Mod\Engines88.dat"

check88 confronta i 120 abbinamenti PCM e i parametri motore.
loader88 emula il caricatore del 2004 con griglie miste e simula le
chiamate a DirectSound. test88 verifica sia i profili individuali sia
il ritorno ai suoni precedenti. Per giudicare il mix serve una gara.

Per la LAN e la frenata dei bot vedere i sorgenti della patch DLL 25.1.

Versione 0.98
overtake19.h limita al 92% del ritmo del giocatore la velocita' del traffico, incluso il reinserimento.
relay49.h mantiene i due inseguimenti e proietta la freccia sullo schermo.
layout84.py prepara le due riserve per pilota. swap57.h aggiorna i due
slot della fisica senza modificare il cruscotto quando cambia il computer.
test91.c verifica il ritmo e la scia a 30, 60 e 120 Hz. testModels91.c
usa slot simulati. verify83.py include check91.py per il caricamento
delle quattro riserve con indirizzi di memoria diversi.

check93.py verifica la chiusura di Sorpasso a obiettivo raggiunto e a tempo scaduto, incluse richieste duplicate e altre modalita'.

Il punteggio di Sorpasso e' 100 per sorpasso piu' 50 per ogni pulito.
clean19 misura la serie attiva, cleanTotal95 tutti i puliti della prova.
test77.c verifica punteggi, penalita', riepilogo e azzeramento.
check95.py verifica il cruscotto invariato e le sei righe dei risultati.
check96.py verifica il tempo corretto nei Record di Sorpasso.
Nelle sole tabelle di Sorpasso il campo dei tempi sul giro (indice 1)
resta riservato ai record precedenti. Il nuovo tempo usa l'indice 4.
Formato, dimensione e checksum dei salvataggi restano invariati.

