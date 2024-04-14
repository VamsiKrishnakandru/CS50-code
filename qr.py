import qrcode

img = qrcode.make("https://youtu.be/xvFZjo5pgG0")
img.save("gr.png", "PNG")
