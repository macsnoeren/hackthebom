#!/usr/bin/python
#
# Needs one library, pycryptodome. Install it in one of these two ways:
#   Ubuntu/Debian: sudo apt install python3-pycryptodome      (its module is called "Cryptodome")
#   PyPI, in a virtual environment: pip install pycryptodome  (its module is called "Crypto")
# Then run, without sudo: python3 documentation/encrypt.py

import os
import re
import sys
import json

from base64 import b64encode, b64decode

try:
    from Cryptodome.Protocol.KDF import PBKDF2
    from Cryptodome.Cipher import AES
    from Cryptodome.Util.Padding import pad, unpad
    from Cryptodome.Hash import SHA512
except ImportError:
    try:
        from Crypto.Protocol.KDF import PBKDF2
        from Crypto.Cipher import AES
        from Crypto.Util.Padding import pad, unpad
        from Crypto.Hash import SHA512
    except ImportError:
        sys.exit("The library pycryptodome is missing, see the top of this file for how to install it.")

from getpass import getpass

password = getpass("Type your password: ")
password2 = getpass("Retype your password: ")

if password != password2:
    print("Passwords are not equal!")
    quit()

salt = b'!\xe0\xec\xf1%2\xe3\xebX\x04\x92\x92\x1a\x11\xe4\xe5' #get_random_bytes(16)
keys = PBKDF2(password, salt, 64, count=1000000, hmac_hash_module=SHA512)
aes_iv = keys[:32]
aes_key = keys[32:]

dir_list = os.listdir( os.path.dirname(__file__) )
for file in dir_list:
    if re.search(r".*\.md$", file):
        # Read the file!
        f = open(os.path.dirname(__file__) + "/" + file, 'r')
        plain = f.read().encode('utf8')
        f.close()

        # Create the cipher
        aes = AES.new(aes_key, AES.MODE_CBC)
        ct_bytes = aes.encrypt(pad(plain, AES.block_size))

        iv = b64encode(aes.iv).decode('utf-8')
        cipher = b64encode(ct_bytes).decode('utf-8')

        # Create the encrypted file
        result = json.dumps({'iv':iv, 'ciphertext':cipher})

        with open(os.path.dirname(__file__) + "/" + file + ".enc", "wb") as f:
            f.write(result.encode('utf8'))
