# Browser flasher to flash the newest firmware

This directory holds the web page that flashes the newest firmware to a bomb from the browser. GitHub Actions
([build.yml](../.github/workflows/build.yml)) builds the firmware and deploys it with this page to GitHub Pages on
every push:

https://macsnoeren.github.io/hackthebom/

## Flash or update a bomb

1. Open the page in a browser that supports Web Serial, such as Chrome or Edge on a computer.
2. Connect the bomb with a USB cable, click **Connect** and choose its serial port.
3. Choose **Install** and leave **Erase device** unticked.

**Erase device** wipes the whole chip, including the stored Wi-Fi password. The bomb then makes a new random
password the first time game 1 or 3 is chosen, and the password on its sticker no longer works. The Wi-Fi name stays the same.
Without erasing, the password is kept.

The bomb prints the Wi-Fi name and password of a game on the serial port (115200 baud) when the game is chosen and when it
starts. To read the password for a sticker, choose game 1 or 3. The open network that the bomb has before the choice needs no
password.

## How it works

- `index.html` is the page; it uses [ESP Web Tools](https://esphome.github.io/esp-web-tools/).
- `manifest.json` is not in this directory: the workflow writes it. Keep `new_install_prompt_erase` set to `true`
  there. Without it, ESP Web Tools erases the whole chip at every installation, without asking.
