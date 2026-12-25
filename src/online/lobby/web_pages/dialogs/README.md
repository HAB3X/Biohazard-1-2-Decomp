# Dialogs

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **dialogs**

**This folder:** The browser's dialog boxes and its error pages.

## How it works

- The boxes a lobby web page can open: a list of choices, a text box typed with the on-screen keyboard, and the page's menu of three.
- While no box is open the page itself takes the pad and keys; closing a box gives them back and shows the pointer again.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [dialog_steps.c](dialog_steps.c)

| Function | What it does |
|---|---|
| `Dialog_PageStep` | No dialog is open: the page itself takes the pad and keys |
| `Dialog_ChoiceStep` | A box with choices on a line each (BDLG_MODE_CHOICE) |
| `Dialog_InputStep` | Keeps the soft keyboard (the on-screen keyboard) marked open while the player types in a page's text box |
| `Dialog_CloseMenu` | Closes the page's menu of three: the page gets the pad again and the pointer shows |
| `Dialog_ResetBoxState` | Closes a box: no box kind, the pointer shows and the page gets the pad again |
| `Dialog_SaveLogin` | Saves the changed login to the memory card after the player answered the login question |
| `BsCsMove05_CapRegist` | A box with two choices at the end of registration |
| `Dialog_Ok` | A box with nothing to choose: confirm or cancel closes it |
| `QuitPage_Run` | The leave dialog (box kind 11, BDLG_KIND_EXIT) |
| `Dialog_NoStep` | The step for dialog mode 8: does nothing |
| `Browser_ClearKeepAccount` | Notes that the account pages' texts are not to be kept (gBrowserKeepAccount 0) |
| `To_NetErrorDialog` | Puts up the network error box (the leave dialog, dialog mode 7) |
| `Dialog_RunStep` | Runs the step of the dialog now open: the dialog mode picks one function from the list at the top of this file (gDialogModeSteps) |

### [error_page.c](error_page.c)

| Function | What it does |
|---|---|
| `BsHtmlMemcpy2` | BsHtmlMemcpy2: adds one piece of text to a web page being written in memory (Bs: lobby web browser) |
| `BsMakeErrorHtml` | BsMakeErrorHtml: writes the lobby's error page (Bs: lobby web browser) |

### [opening_and_running.c](opening_and_running.c)

| Function | What it does |
|---|---|
| `BsCsMain` | Runs the dialogs' current step (the dialog run step, from the list at the top of this file) |
| `Dialog_Close` | Closes the dialog box with the sound of the player's answer (1 yes: the confirm sound; 0 no: the cancel sound) and gives the controller back to the page |
| `Form_SetLoginId` | Keeps the login ID a sign-up page gives in a comment (a note in the page's HTML that the page does not show) |
| `Browser_OpenDialog` | Opens a dialog box of the given kind (BDLG_KIND_\*) with the choice cursor on the given line, hides the pointer and switches the dialogs to the choice step ... |
| `Page_SetKind` | Keeps what the page is to the game (a page of the online service's account pages says it in its text) and opens the dialog it asks for |

### [signin_error.c](signin_error.c)

| Function | What it does |
|---|---|
| `Portal_ShowErrorPage` | Portal_ShowErrorPage: shows an error page when the game's online service turns the player's sign-in down |

Made by `tools/signs.py`.
