# VMU write integrity

Close the game before copying a card, changing profiles or switching builds.
Use one local folder per profile and keep regular backups. Windows v0.9.7-beta includes these changes.

## What happens during a save

The image stays a raw 131,072-byte Dreamcast card. The runtime locks a sibling
file ending in .lock before reading a card and holds it until the card closes.
The file can remain after exit. The OS releases the lock even after a crash.
Leave the lock file in place. If opening fails, close other sessions and check
folder permissions. A different card can open independently. Older players, external editors and network or cloud storage are outside this
cooperative locking guarantee.

On Windows the previous caller-derived sidecar allowed a second writer through
trailing periods, spaces and NTFS short names. The runtime now queries filesystem
metadata with GetFinalPathNameByHandleW before reading card contents. It locks
the resolved long name and uses it for each replacement. A new card uses its
resolved parent and an unambiguous leaf. Ordinary ancestor junctions resolve
to their target. Final reparse entries, multiply linked files, trailing spaces
or periods, alternate streams, missing names containing a tilde and unsupported
namespace paths are refused. Use ordinary local drive paths within Win32 length
limits. Keep the profile directory stable during play.

Windows 10 separate-process checks passed for trailing periods and spaces,
both directions of a real 8.3 alias, lock retention through replacement,
byte preservation and reopening after release. No alias case was skipped.
The seven upstream card tests passed. On volumes without short names the
harness reports an explicit skip.

A missing card follows the existing creation policy. Creation cannot replace
an existing file. A wrong size, unreadable card or nonregular path stops loading.
The folder must allow creating files. A correct size alone cannot detect damaged
campaign data.

Each changed guest write stages one complete image beside the card. Identical
writes skip disk access. The runtime checks the byte count, flushes, checks
the size and closes the staging file before publication. Windows uses
FlushFileBuffers and same-volume MoveFileExW with write-through and replacement
only for updates. POSIX uses fsync and rename for updates, link for exclusive
creation, then syncs the parent directory. A directory sync failure after
publication is logged as uncertain durability because replacement already
succeeded. POSIX replacements use private user permissions.

Before publication, failure keeps the old image, rolls back the changed bytes
in memory and returns a Maple file error. Check the runtime error log, disk
space and folder permissions before retrying. Cleanup targets only this
operation's temporary file. A crash may leave a .tmp. file. The runtime ignores
it and never automatically restores it. There is no delete-first fallback.

The boundary is one guest write. A game save can span many writes, so a crash
can still interrupt a logical save. Filesystem and device caches affect power
loss behavior. No backup generations or full-profile recovery are provided.

## Developer verification

Apply patches/dreamcomp/vmu-integrity.patch to Dreamcomp
2f7b7c333e1600ba70c506b86ae1789edf8d5447 through Setup-WindowsAlpha.ps1.
Rebuild the runtime and boot object together because MemoryCard changed size.
With Python 3 and a C++20 GNU-style compiler on PATH, run
`python scripts/Test-Vmu.py path/to/patched/dreamcomp` from the port root.
CXX can name the compiler executable. Run without Python optimization.
The harness creates a private temporary directory and never takes a card path.
Expected errors on stderr exercise failure handling. Faults exist only in the
test build.

Windows 10 x64 passed synthetic creation, reload, exact byte comparisons,
short write, failed flush, failed replacement, sharing denial, invalid files,
process exit before publication, lock contention, independent cards and lock
release. POSIX and physical power loss remain untested. A 100-write local
comparison averaged 2.26 ms for direct writes and 7.65 ms for durable staging.
The benchmark measures synchronous file operations. The Windows beta also passed packaged save, fresh-process reload, and a blocked replacement with the prior card preserved. Frame-time impact remains unmeasured.
