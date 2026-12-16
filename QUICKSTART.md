## Quick start

Prerequisites: the host tools from the
[Zephyr Getting Started Guide](https://docs.zephyrproject.org/latest/develop/getting_started/index.html)
and STM32CubeProgrammer for flashing.

Create a workspace and a virtual environment (Linux/macOS):

```sh
mkdir rc && cd rc
git clone <repository-url> receipt-capture
python3 -m venv .venv
. .venv/bin/activate
```

Windows (Command Prompt):

```bat
mkdir %USERPROFILE%\rc && cd /d %USERPROFILE%\rc
git clone <repository-url> receipt-capture
py -3.12 -m venv .venv
.venv\Scripts\activate.bat
```

Then, on all systems:

```sh
pip install west
west init -l receipt-capture
west update --narrow -o=--depth=1
pip install -r zephyr/Scripts/requirements.txt
west zephyr-export
cd zephyr
west sdk install -t arm-zephyr-eabi
cd ../receipt-capture
west build -p -b stm32f746g_disco .
west flash
```

### Troubleshooting
- **Windows, "requires '7z'":** add `C:\Program Files\7-Zip` to PATH.
- **"Old ST-LINK firmware":** upgrade it in STM32CubeProgrammer (Firmware upgrade).

### Check
Connect USB to the ST-LINK port (CN14). Serial console: 115200 8N1
(Windows: PuTTY on the ST-LINK COM10 port).

- Display: eight color bars inside a white frame
- LD1 toggles once per second
- Console: `alive 0`, `alive 1`, ...