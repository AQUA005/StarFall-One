# Puts the pictures from game/assets/ inside the finished web page,
# so StarFall.html stays ONE file that works offline and on a phone.
# (build.sh runs this automatically after compiling the C++.)
import base64, os, sys

here = os.path.dirname(os.path.abspath(__file__))
folder = os.path.join(here, "assets")
names = {                                  # name used by the game -> file
    "ore": "ore-lumen.png",                # the glowing ore crystal (ships are drawn in C++ now)
}

parts = []
for key, file in names.items():
    data = open(os.path.join(folder, file), "rb").read()
    kind = "image/jpeg" if file.endswith(".jpg") else "image/png"
    parts.append('"%s":"data:%s;base64,%s"' % (key, kind, base64.b64encode(data).decode()))
script = "<script>window.ASSETS={" + ",".join(parts) + "};</script>"

page = sys.argv[1]
html = open(page).read()
if "<!--ASSETS-->" not in html:
    sys.exit("could not find <!--ASSETS--> in " + page)
open(page, "w").write(html.replace("<!--ASSETS-->", script, 1))
print("packed %d pictures into %s" % (len(names), page))
