# hello_notify

Smallest useful PS5 test payload: it shows the notification **"Hello - AmiRAli"** and exits.
If you see the notification, your toolchain, build and loader chain all work.

## Files
- `main.c` - the payload (plain C, POSIX + one Sony API)
- `Makefile` - uses ps5-payload-sdk's toolchain file
- `.github/workflows/build.yml` - builds the ELF on GitHub, no local setup

## Option A - build locally (Linux/macOS/WSL)
1. Install clang-18 and lld-18.
2. Download `ps5-payload-sdk.zip` from the SDK's latest release and unzip it to `/opt`
   (SDK: https://github.com/ps5-payload-dev/sdk).
3. Build:
       export PS5_PAYLOAD_SDK=/opt/ps5-payload-sdk
       make
   Output: `hello_notify.elf`

## Option B - build on GitHub (no setup)
1. Create a new repo and upload this folder (keep `.github/workflows/build.yml`).
2. Actions tab -> build-elf -> Run workflow.
3. Download `hello_notify.elf` from the run's artifacts.

## Run
1. Jailbreak the console and start an ELF loader (elfldr, port 9021).
2. Send the ELF:
       export PS5_HOST=<console ip>
       make test
   or manually:
       nc -w1 <console ip> 9021 < hello_notify.elf
3. The notification appears on screen.

## Notes
- The Makefile follows the SDK's usual layout (`toolchain/prospero.mk`, `$(PS5_DEPLOY)`).
  If your SDK version differs, copy the Makefile from the SDK's `samples/hello_world`
  and just swap the source/ELF names.
- To change the text, edit `NOTIFY_TEXT` in `main.c`.
