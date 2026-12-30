from PIL import Image
import numpy
import glob

for filepath in glob.glob("./data/*/*.txt"):
    with open(filepath) as file:
        arr = numpy.array([[int(c) for c in line.strip()] for line in file.readlines()], dtype=bool)

        image = Image.fromarray(~arr)

        image.save(f"./images/{filepath.replace("./data", "").replace(".txt", "")}.png")
