# Prompt the user for the input file
filename = input("Enter the filename: ")

# Store the file extension in a variable
list = filename.strip().lower().rsplit(sep=".", maxsplit=1)

# Based on the file extension print the MIME type
if len(list) == 2:
    match list[1]:
        case "gif":
            print("image/gif")
        case "jpg" | "jpeg":
            print("image/jpeg")
        case "png":
            print("image/png")
        case "pdf":
            print("application/pdf")
        case "txt":
            print("text/plain")
        case "zip":
            print("application/zip")
        case _:
            print("application/octet-stream")
else:
    print("application/octet-stream")

