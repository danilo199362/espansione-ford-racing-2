"""Compile the supplementary native x86 module and run its offline checks."""
from pathlib import Path
import os,subprocess
def build311(target):
    src=Path(__file__).resolve().parent
    vswhere=Path(os.environ['ProgramFiles(x86)'])/'Microsoft Visual Studio/Installer/vswhere.exe'
    vs=Path(subprocess.check_output([vswhere,'-latest','-products','*','-requires','Microsoft.VisualStudio.Component.VC.Tools.x86.x64','-property','installationPath'],text=True).strip())
    vc=vs/'VC/Auxiliary/Build/vcvars32.bat'
    if not vc.is_file():raise RuntimeError('Visual Studio C++ x86 build tools missing')
    batch=target/'native.cmd'
    batch.write_text(f"""@echo off
call "{vc}" >nul
if errorlevel 1 exit /b 1
cl /nologo /utf-8 /O2 /MT /LD /D_CRT_SECURE_NO_WARNINGS "{src/'Collection311.c'}" /link /OUT:collection.asi /Brepro
if errorlevel 1 exit /b 1
cl /nologo /utf-8 /O2 /MT /D_CRT_SECURE_NO_WARNINGS "{src/'Check311.c'}" /link /BASE:0x10000000 /OUT:Check311.exe
if errorlevel 1 exit /b 1
Check311.exe
if errorlevel 1 exit /b 1
cl /nologo /utf-8 /O2 /MT /LD /D_CRT_SECURE_NO_WARNINGS "{src/'Directions314.c'}" /link /OUT:directions.asi /Brepro
if errorlevel 1 exit /b 1
cl /nologo /utf-8 /O2 /MT /D_CRT_SECURE_NO_WARNINGS "{src/'Check314.c'}" /link /BASE:0x10000000 /OUT:Check314.exe
if errorlevel 1 exit /b 1
Check314.exe
""",encoding="mbcs")
    subprocess.run([os.environ['COMSPEC'],'/d','/c',batch.name],cwd=target,check=True)
