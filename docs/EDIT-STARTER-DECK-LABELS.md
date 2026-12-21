# Edit the starter deck labels

This development tool edits the five color labels on the English v1.2 starter-deck selection screen. The game reads your edits from a plain-text file in your profile. This build supports display labels on that screen. The starter decks, card contents and saved deck names keep their original data.

## Export and edit

1. Use a development build that includes this feature. Start with a disposable profile if you are testing changes.
2. From the developer checkout, export the current built-in labels. Replace `PATH-TO-PROFILE` with the folder that contains the build's `settings.ini`.

   ```powershell
   python scripts/Edit-StarterDeckLabels.py export "PATH-TO-PROFILE"
   ```

3. Open `starter-deck-labels.tsv` in Notepad. Keep the first line, the IDs in the left column and the tabs between columns. Change only the labels in the right column. Each label accepts one to five ASCII letters, with spaces allowed between letters. For example, change the label for `white` to `Ivory`.
4. Check your file and restart the development build. It reads the file during startup and applies it to the starter-deck selection screen.

   ```powershell
   python scripts/Edit-StarterDeckLabels.py check "PATH-TO-PROFILE"
   ```

Export refuses to overwrite an existing table. If you want a fresh export, rename your old table first. Renaming the file also returns the build to its default labels. An invalid or unreadable table falls back to the defaults as a group. The `check` command identifies the row that needs attention.

Standalone and RecompLauncher use their respective profile folders. For a development run with `--settings FILE` or `DREAMCOMP_SETTINGS`, put the table next to that settings file. This tool works with existing local imports and keeps edits out of the disc image, generated C++, and saves.
