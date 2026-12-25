# Dialogs

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **dialogs**

**This folder:** The browser's dialog boxes and its error pages.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [dialog_steps.c](dialog_steps.c)

| Function | What it does |
|---|---|
| `Dialog_PageStep` | No dialog is open: the page itself takes the pad and keys |
| `Dialog_ChoiceStep` | A box with choices on a line each (BDLG_MODE_CHOICE) |
| `Dialog_InputStep` | Keeps the soft keyboard open (its state BDLG_INPUT_OPEN) while the player types in a page's text box |
| `Dialog_CloseMenu` | Closes the page's menu of three: the page gets the pad again and the pointer shows |
| `Dialog_ResetBoxState` | Closes a box: no box kind, the pointer shows and the page gets the pad again |
| `Dialog_SaveLogin` | Saves the changed login (Account_SaveChanged), a step a frame, after the player answered the login question |
| `BsCsMove05_CapRegist` | A box with two choices at the end of registration |
| `Dialog_Ok` | A box with nothing to choose: confirm or cancel closes it |
| `QuitPage_Run` | The leave dialog (box kind 11) |
| `Dialog_NoStep` | The step for dialog mode 8: does nothing |
| `Browser_ClearKeepAccount` | Clears gBrowserKeepAccount, so the account pages' texts are not kept |
| `To_NetErrorDialog` | Puts up the network error box (the leave dialog, mode 7) |
| `Dialog_RunStep` | Runs the step of the dialog now open, from its table by BrowserSub.dlgMode |

### [error_page.c](error_page.c)

| Function | What it does |
|---|---|
| `BsHtmlMemcpy2` | BsHtmlMemcpy2: adds one piece of text to a web page being written in memory (Bs: lobby web browser) |
| `BsMakeErrorHtml` | BsMakeErrorHtml: writes the lobby's error page (Bs: lobby web browser) |

### [opening_and_running.c](opening_and_running.c)

| Function | What it does |
|---|---|
| `BsCsMain` | Runs the dialogs' step (BrowserSub.dlgStep, DLG_STEP_\*) |
| `Dialog_Close` | Closes the dialog with the sound of its answer (1 yes, 0 no) and gives the pad back to the page |
| `Form_SetLoginId` | Keeps the login id a sign-up page gives in its comment (MH2's Form_SetLoginId, without the second copy) |
| `Browser_OpenDialog` | Opens the dialog box of a kind (BDLG_KIND_\*) with the choice cursor on choice number cursor (MH2's Browser_OpenDialog) |
| `Page_SetKind` | Keeps what the page is to the game and opens the dialog it asks for (MH2's Page_SetKind): on the menu reached from the top page with another login id than the ... |

### [signin_error.c](signin_error.c)

| Function | What it does |
|---|---|
| `Portal_ShowErrorPage` | Portal_ShowErrorPage: shows an error page when the game's online service turns the player's sign-in down |

Made by `tools/signs.py`.
