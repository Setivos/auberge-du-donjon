"""Les icônes du jeu, à partir de l'image carrée dessinée par le jeu (tools/test_pc.sh icone, source/titre.h) : python3 tools/icone.py <icone.bmp>
icon-large.png : l'image entière, pour l'icône adaptative d'Android, qui en rogne les bords ; icon.png et icon.jpg (Switch) : les deux tiers du milieu."""
import sys
from PIL import Image
i = Image.open(sys.argv[1]).convert('RGB'); c = i.width; b = c // 6
assert i.width == i.height, "l'image doit être carrée"
i.resize((512, 512), Image.LANCZOS).save('icon-large.png')
m = i.crop((b, b, c - b, c - b))
m.resize((512, 512), Image.LANCZOS).save('icon.png')
m.resize((256, 256), Image.LANCZOS).save('icon.jpg', quality=92)
