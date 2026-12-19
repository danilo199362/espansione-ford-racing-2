# FR2 - Espansione DLL 2.1

[English installation guide for both packages](INSTALL_EN.txt) · [License](LICENSE.txt)

Aggiunge auto, piste e modalità a Ford Racing 2 PC 2004. Per installarla servono la patch DLL 25.1 e i dati locali di Ford Racing 3. La gestione LAN resta nella patch.

L'installer è in inglese. La lingua del gioco, le DLL e la generazione locale dei dati restano invariate. Se hai già installato questa versione, puoi continuare a usarla. L'impronta dell'installer cambia rispetto al pacchetto precedente.

L'installer pronto all'uso è `Installa-FR2-Espansione-DLL-2.1.exe`. Per installazione, rimozione e aggiornamento leggi [LEGGIMI.txt](LEGGIMI.txt). Per la compilazione non servono i giochi. La procedura non installa nulla nelle loro cartelle e lascia intatto `fr2.exe`.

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
Get-FileHash -Algorithm SHA256 -LiteralPath '.\Installa-FR2-Espansione-DLL-2.1.exe', '.\dist\Installa-FR2-Espansione-DLL-2.1.exe'
```

SHA-256 dell'installer di riferimento

```text
80cc208fe4d5a1001916d7d79648dd5b4c3e703fc6adcf1bd48b00eee4b7cc69
```

## Riproducibilità

Ambiente di riferimento con Python 3.12.8 x64, Zig 0.17.1 e csc.exe 14.8.10001.0 di .NET Framework. Versioni diverse possono dare impronte diverse. Mantieni `.gitattributes` nel repository per conservare i byte originali anche nei file di testo.

Il compilatore genera ogni volta una data e un identificativo del modulo. Lo script release_meta.py azzera la data e calcola l'identificativo dai contenuti appena compilati. Le date dei file compressi sono fisse. La verifica confronta l'intero risultato con le impronte di questa revisione.

## Sorgenti e dati di partenza

- `Sorgenti/Package.cs` e gli altri file C# generano il convertitore e l'installer. `events.c` e le intestazioni contengono la logica dell'espansione.
- `Sorgenti/Patch251` contiene una copia dei soli sorgenti e dati di base necessari alla compilazione e ai test. L'installer non distribuisce i plugin della patch.
- LocalAssets.cs verifica gli input e i risultati delle 786 trasformazioni mediante le impronte di manifest.txt. Generazione contiene le regole per i modelli, gli effetti e i percorsi. I file sono prodotti in una cartella temporanea dai dati locali di FR2 e FR3. Alla fine vengono applicate le correzioni della 2.1. Conserva FR2-Backup-Expansion per la disinstallazione.
- L'installer include un interprete Python temporaneo per eseguire le regole senza installare Python sul PC. archive.py estrae i componenti necessari dalla [distribuzione ufficiale CPython 3.12.8 x64](https://www.python.org/ftp/python/3.12.8/python-3.12.8-embed-amd64.zip) verificata tramite SHA-256. [Licenza Python](Sorgenti/vendor/PYTHON-LICENSE.txt). Per ricompilare servono i prerequisiti sopra indicati.

[Note tecniche e test](Sorgenti/README.txt) · [Impronte del pacchetto](SHA256.txt)

## Licenza del progetto

La [licenza](LICENSE.txt) permette di usare, modificare e ridistribuire il codice del progetto e le relative build. Conserva licenza e crediti. Se distribuisci una versione modificata, indica chiaramente che è una versione modificata non ufficiale sia nella pagina di distribuzione sia nel pacchetto e descrivi brevemente le modifiche.

Le autorizzazioni riguardano i contributi originali del progetto. I diritti sui giochi e sui materiali di terzi restano ai rispettivi titolari.
