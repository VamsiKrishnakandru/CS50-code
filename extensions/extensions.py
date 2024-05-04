# Prompt the user for the input file
filename = input("Enter the filename: ")

match filename.strip().lower().rsplit(sep=".", maxsplit=1)[1]:
    case "gif":
        print("image/gif")
    case "jpg" | "jpeg":
        print("image/jpeg")
    case _:
        print("application/octet-stream")

