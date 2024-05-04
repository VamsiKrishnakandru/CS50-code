def main():
    # Prompt the user for the time
    time = input("Enter the time: ").strip().lower().partition(" ")
    print(time)
    if time[2] == "a.m." or time[2] == "p.m.":
        if time[2] == "a.m.":
            hours = convert(time[0])
        else:
            hours = convert(time[0])
            hours += 12
    else:
        hours = convert(time[0])
    if 7 <= hours <= 8:
        print("breakfast time")
    elif 12 <= hours <= 13:
        print("lunch time")
    elif 18 <= hours <= 19:
        print("dinner time")


def convert(time):
    hours, minutes = time.split(":")
    hours = float(hours) + float(minutes) / 60 * 100
    return hours


if __name__ == "__main__":
    main()

