<img title="42_tinky-winkey" alt="42_tinky-winkey" src="./utils/banner.png" width="100%">

<br>

# `Tinky Winkey` - Service Windows et Keylogger

Implémentation d'un service Windows avec keylogger bas niveau en langage C

## Table des matières

- [Présentation du projet](#présentation-du-projet)
- [Architecture générale](#architecture-générale)
- [Service svc.exe](#service-svcexe)
- [Keylogger winkey.exe](#keylogger-winkeyexe)
- [Setup environment](#setup-environment)
- [Grade](#grade)

<br>

## Présentation du projet

Le projet **Tinky Winkey** implémente un système complet de surveillance des entrées clavier sous Windows. Il se compose de deux exécutables interdépendants : un service Windows qui gère le cycle de vie et un keylogger qui capture les frappes clavier en temps réel.

L'implémentation respecte les standards Windows et utilise exclusivement les APIs officielles fournies par le système d'exploitation. Le projet démontre une compréhension approfondie du modèle de sécurité Windows, de la gestion des services et des hooks systèmes bas niveau.

<br>

## Architecture générale

Le projet repose sur une architecture client-service bien séparée. Le service `svc.exe` agit comme orchestrateur, tandis que `winkey.exe` fonctionne en tant que worker indépendant. Une communication implicite se fait via des événements système et des handles SYSTEM.

L'isolation des deux composants garantit la stabilité : l'arrêt du service ne bloque jamais le keylogger, et vice versa. La gestion des privilèges se fait à travers la duplication des tokens de processus SYSTEM.

<br>

## Service svc.exe

Le service Windows `svc.exe`, enregistré sous le nom `tinky` auprès du Service Control Manager, fournit quatre commandes pour gérer son cycle de vie complet.

La commande `install` crée le service auprès du SCM avec un mode de démarrage à la demande. La commande `start` déclenche l'initialisation du service, qui commence par récupérer le token SYSTEM depuis le processus `winlogon.exe` puis lance le keylogger avec ces privilèges de base. La commande `stop` arrête le service proprement en terminant le keylogger et en notifiant le SCM de l'arrêt. La commande `delete` supprime entièrement le service du registre système.

Le service garantit qu'une seule instance de keylogger s'exécute à la fois, même en cas de redémarrage anormal. Lors de l'arrêt, il tue systématiquement le processus de keylogger pour assurer un nettoyage complet.

<br>

## Keylogger winkey.exe

Le keylogger `winkey.exe` capture l'intégralité de l'activité clavier par le biais d'un hook bas niveau installé globalement sur le système. Il fonctionne en arrière-plan sans interface utilisateur visible.

Le keylogger détecte automatiquement chaque changement de fenêtre active et enregistre son titre avec un timestamp précis au format `JJ.MM.AAAA HH:MM:SS`. Pour chaque pression de touche, il convertit le code virtuel en caractère lisible en respectant la disposition clavier actuelle de l'utilisateur et l'encodage UTF-8. Les touches spéciales (Shift, Ctrl, Alt, Entrée, Tab, Backspace) reçoivent des étiquettes explicites pour la lisibilité.

Toutes les données sont consignées dans `winkey.log` avec un format structuré associant le contexte de la fenêtre active, le timestamp et la séquence de touches. Un mutex au niveau système empêche l'exécution de plusieurs instances simultanées.

<br>

## Setup environment

```cmd
"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
```
> Ceci afin de garantir que les outils de compilation sont correctement configurés pour la construction du projet (notamment `nmake` et `cl.exe`).

<br>

## Grade

<img src="./utils/105.png" alt="Grade" width="150">

<br>

## Authors

<table>
	<tr>
		<td align="center">
			<a href="https://github.com/0xOnyx" target="_blank">
				<img src="https://img.icons8.com/?size=100&id=tZuAOUGm9AuS&format=png&color=000000" width="40" alt="GitHub Icon"/><br>
				<b>Jérémy</b>
			</a>
		</td>
		<td align="center">
			<a href="https://github.com/aceyzz" target="_blank">
				<img src="https://img.icons8.com/?size=100&id=tZuAOUGm9AuS&format=png&color=000000" width="40" alt="GitHub Icon"/><br>
				<b>Cédric</b>
			</a>
		</td>
	</tr>
</table>
