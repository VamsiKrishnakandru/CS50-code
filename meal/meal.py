def main():

    # Prompt the user for the time
    time = input("Enter the time: ").strip().lower().partition(" ")

    # Check if the user has given am or pm in the input
    if time[2] == "a.m." or time[2] == "p.m.":
        if time[2] == "a.m.":
            hours = convert(time[0])
        else:
            hours = convert(time[0])
            hours += 12
    else:
        hours = convert(time[0])

    # Check for what time is it
    if 7.0 <= hours <= 8.0:
        print("breakfast time")
    elif 12.0 <= hours <= 13.0:
        print("lunch time")
    elif 18.0 <= hours <= 19.0:
        print("dinner time")


def convert(time):
    hours, minutes = time.split(":")
    hours = float(hours) + (float(minutes) / 60)
    return hours


if __name__ == "__main__":
    main()

