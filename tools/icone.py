"""L'icône du jeu, à partir d'une capture de la page Équipement (tools/test_pc.sh base) : python3 tools/icone.py <10-menu.bmp>"""
import sys
from PIL import Image
i = Image.open(sys.argv[1]).convert('RGB'); L, H = i.size; c = int(H * .40)
i.crop((int(L * .285 - c / 2), int(H * .135), int(L * .285 + c / 2), int(H * .135) + c)).resize((512, 512), Image.LANCZOS).save('icon.png')
Image.open('icon.png').resize((256, 256), Image.LANCZOS).save('icon.jpg', quality=92)
