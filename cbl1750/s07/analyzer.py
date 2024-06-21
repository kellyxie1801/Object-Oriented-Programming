def replaceNonAlphabetic(string):
    return ''.join('' if not c.isalpha() and not c == ' ' else c for c in string)

def countOccurences(string):
    freq = {}
    for char in string:
        if char in freq:
            freq[char] += 1
        else:
            freq[char] = 1
    return freq

def findMostUsed(dico):
    letters = []
    max = 0
    for key in dico:
        if dico[key] > max:
            max = dico[key]
    for key in dico:
        if dico[key] == max:
            letters.append(key)
    letters.sort()
    return letters, max

try:
    with open("text.txt", 'r') as f:
        lines = f.readlines()
    lines = [l.strip() for l in lines]
    lines = [l.lower() for l in lines if l]
    lines = [replaceNonAlphabetic(l) for l in lines] 

    wordList = [l.split(" ") for l in lines]

    text = (''.join(lines)).replace(' ', '')

    occurences = countOccurences(text)

    mostUsedLetters = findMostUsed(occurences)

    nLines = len(lines)
    nWords = sum(len(w) for w in wordList)
    average = nWords/nLines
    nLetters = len(text)
    mostUsedLettersLetters = ", ".join(mostUsedLetters[0])
    mostUsedLettersNumber = mostUsedLetters[1]
    nUsedLetters = len(occurences)

    analysis = """Analyze for text.txt
    -- nLines : {:d}
    -- nWords : {:d} ({:.2f})
    -- nLetters : {:d}
    -- most used letter(s) : {} ({:d})
    -- number of different letter used : {:d}"""

    print(analysis.format(nLines, nWords, average, nLetters, mostUsedLettersLetters, mostUsedLettersNumber, nUsedLetters))
except FileNotFoundError:
    print("ERROR: could not read the text.txt file")