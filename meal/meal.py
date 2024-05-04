def main():
    # Prompt the user for the time
    time = input("Enter the time: ").strip().lower().partition(" ")
    if time[2] == "a.m." or time[2] == "p.m.":
        if time[2] == "a.m.":
            convert(time[0])
        else:
            convert(time[0])
    else:
        convert(time[0])


def convert(time):
    hours, minutes = time.split(":")


if __name__ == "__main__":
    main()

