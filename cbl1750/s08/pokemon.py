MAX_POKEBALL = 3

class Stat:
    def __init__(self, lTB):
        self.base = 0
        self.current = 0
        self.limitToBase = lTB
    
    def setBase(self, value):
        if (value <= 0):
            self.base = 0
            self.current = 0
        elif (value >= 100):
            self.base = 100
            self.current = 100
        else:
            self.base = value
            self.current = value

    def operatorIncr(self):
        if (self.base + 2 <= 0):
            self.base = 0
        elif (self.base + 2 >= 100):
            self.base = 100
        else:
            self.base += 2

    def recharge(self):
        self.current = self.base
        
    def modify(self, delta):
        if (self.current + delta <= 0):
            self.current = 0
        elif (self.limitToBase):
            if (self.current + delta >= self.base):
                self.current = self.base
            else:
                self.current += delta
        elif (self.current + delta >= 100):
            self.current = 100
        else:
            self.current += delta

    def toString(self):
        return str(self.current) + "/" + str(self.base)

class WrongNameError(Exception):
    def __init__(self, n):
        self.name = n

    def __str__(self):
        return f"ERROR : encountered unknown Pokemon ({self.name}), exiting ..."

class NegativeLevelError(Exception):
    def __init__(self, n):
        self.name = n

    def __str__(self):
        return f"ERROR : negative level for {self.name}, exiting ..."

class IncompleteStrategyError(Exception):
    def __init__(self, n, s):
        self.name = n
        self.strategy = s
    
    def __str__(self):
        string = f"ERROR : incomplete strategy for {self.name} ("
        while len(self.strategy) > 0:
            string += self.strategy[0]
            self.strategy.pop(0)
            if len(self.strategy) > 0:
                string += " "
        string += "), exiting ..."
        return string

class WrongStrategyValue(Exception):
    def __init__(self, n, i):
        self.name = n
        self.input = i
        
    
    def __str__(self):
        return f"ERROR : wrong strategy input for {self.name} ({self.input}), exiting ..."

class WrongStrategyString(Exception):
    def __init__(self, n, i):
        self.name = n
        self.input = i
    
    def __str__(self):
        string = ""
        for i in self.input:
            string += self.input[0]
            self.input.pop(0)
            if len(self.input) > 0:
                string += " "
        return f"ERROR : wrong strategy input for {self.name} ({string}), exiting ..."

class Attack:
    def __init__(self, power=0):
        self.power = power
    
    def getDamage(self, caster, target):
        if self.power == 0:
            return 0
        
        p = self.power
        a = getattr(getattr(caster, "atk"), "current")
        la = getattr(caster, "level")
        d = getattr(getattr(target, "dfe"), "current")
        ld = getattr(target, "level")
        lm = (getattr(caster, "level") + getattr(target, "level")) / 2.0

        return int(max(p*(a*la - d*ld)/(100.0 * lm), 0.0) + 1)
    
    def execute(self, caster, target):
        dmg = self.getDamage(caster, target)
        if getattr(caster, "affected"):
            setattr(caster, "affected", False)
            dmg = 0
        getattr(target, "hp").modify(-dmg)
        self.specialEffect(caster, target, dmg)
        return caster, target
    
    def specialEffect(self, caster, target, dmg):
        pass

class Ember(Attack):
    def __init__(self):
        super().__init__(20)

class Drain(Attack):
    def __init__(self):
        super().__init__(15)
    
    def specialEffect(self, caster, target, dmg):
        add = int(0.5 * dmg + 1)
        getattr(caster, "hp").modify(add)

class Headbutt(Attack):
    def __init__(self):
        super().__init__(25)
    
    def specialEffect(self, caster, target, dmg):
        getattr(caster, "hp").modify(-4)

class Sleep(Attack):
    def specialEffect(self, caster, target, dmg):
        getattr(caster, "hp").modify(14)
        setattr(caster, "asleep", True)

class Snore(Attack):
    def specialEffect(self, caster, target, dmg):
        getattr(target, "dfe").modify(-1)

class Reinforce(Attack):
    def specialEffect(self, caster, target, dmg):
        getattr(caster, "dfe").modify(1)

class Roar(Attack):
    def specialEffect(self, caster, target, dmg):
        getattr(caster, "atk").modify(1)

class SleepPowder(Attack):
    def specialEffect(self, caster, target, dmg):
        setattr(target, "asleep", True)

class Growl(Attack):
    def specialEffect(self, caster, target, dmg):
        getattr(target, "atk").modify(-1)

class WaterCanon(Attack):
    def __init__(self):
        super().__init__(15)
    
    def specialEffect(self, caster, target, dmg):
        getattr(target, "dfe").modify(-1)

class Carapace(Attack):
    def specialEffect(self, caster, target, dmg):
        getattr(caster, "dfe").modify(2)

class Protect(Attack):
    def specialEffect(self, caster, target, dmg):
        setattr(target, "affected", True)

class TeamRocket:
    loot = []
    
    @classmethod
    def infos(cls):
        print("Pokemon stolen by TeamRocket :")
        if len(cls.loot) == 0:
            return
        for i in range(len(cls.loot)):
            print("-", cls.loot[i])
    
    def __init__(self, pokemon):
        self.loot.append(pokemon)
    
class Trainer:
    def __init__(self):
        self.pokeList = []
    
    def readFile(self, line):
        line = line.strip().split()
        name = line[0]
        line.pop(0)

        level = 1
        if name != "TeamRocket":
            if len(line) == 0:
                print(f"WARNING : no level nor strategy given for {name} in input file, using level=1 and 0 1 2 as default strategy")
                line += ["0", "1", "2"]
            else:
                level = int(line[0])
                if level < 0:
                    raise NegativeLevelError(name)
                line.pop(0)

        if name == "Ronflex":
            pokemon = Ronflex(level)
        elif name == "Dracofeu":
            pokemon = Dracofeu(level)
        elif name == "Florizarre":
            pokemon = Florizarre(level)
        elif name == "Tortank":
            pokemon = Tortank(level)
        elif name == "TeamRocket":
            if len(self.pokeList) > 0:
                TeamRocket(self.pokeList[0])
                self.pokeList.pop(0)
            return True
        else:
            raise WrongNameError(name)
        if len(line) == 0:
            print(f"WARNING : no strategy given for {name} in input file, using 0 1 2 as default strategy")
            line += ["0", "1", "2"]
        pokemon.readStrategy(line)
        pokemon.setup()
        
        return pokemon
    
    def encounter(self, inputFile):
        print("Wandering in the high grass ...")
        lines = inputFile.split("\n")
        for l in lines:
            pokemon = self.readFile(l)
            if pokemon == True:
                continue
            if len(self.pokeList) < MAX_POKEBALL:
                self.pokeList.append(pokemon)
                print(" -- captured :", pokemon)
                continue
            while True:
                self.pokeList[0].rest()
                win = self.pokeList[0].fightWith(pokemon)
                if win:
                    print(" --", self.pokeList[0], "won against", pokemon)
                    self.pokeList[0].levelUp()
                    Pokemon.number -= 1
                    break
                else:
                    print(" --", self.pokeList[0], "lost against", pokemon)
                    pokemon.recharge()
                    self.pokeList.pop(0)
                    Pokemon.number -= 1
                    if len(self.pokeList) == 0:
                        Pokemon.number -= 1
                        break
                    
class Pokemon:
    number = 0

    def __init__(self, name, level):
        self.strategy = []
        self.moves = []
        self.name = name
        self.level = level
        self.currentMove = 0
        self.asleep = False
        self.affected = False
        self.hp = Stat(True)
        self.atk = Stat(False)
        self.dfe = Stat(False)
        Pokemon.number += 1
    
    def __eq__(self, other):
        return False
    
    @classmethod
    def infos(cls):
        print(f"Number of Pokemons in the area : {Pokemon.number}")
    
    def isKO(self):
        return self.hp.current <= 0
    
    def setup(self):
        pass
    
    def rest(self):
        self.hp.recharge()
        self.atk.recharge()
        self.dfe.recharge()
        
        self.asleep = False
        self.affected = False
        
        self.currentMove = 0
    
    def recharge(self):
        self.atk.recharge()
        self.dfe.recharge()

        self.affected = False

        self.currentMove = 0
    
    def levelUp(self):
        self.hp.operatorIncr()
        self.atk.operatorIncr()
        self.dfe.operatorIncr()

        self.level += 1

        self.affected = False
    
    def __str__(self):
        return self.name + " (hp: " + self.hp.toString() + ", atk: " + self.atk.toString() + ", def: " + self.dfe.toString() + ", lvl: " + str(self.level) + ")"
    
    def attack(self, other):
        if self.isKO() or other.isKO():
            return self, other
        if self.asleep:
            self.asleep = False
            return self, other
        
        self, other = self.moves[self.strategy[self.currentMove]].execute(self, other)
        
        self.currentMove += 1
        self.currentMove %= len(self.moves)
        
        return self, other
    
    def fightWith(self, other):
        for i in range(200):
            if self.isKO() or other.isKO():
                break
            self, other = self.attack(other)
            other, self = other.attack(self)

        return not self.isKO()
    
    def readStrategy(self, tokens):
        for i in range(min(3, len(tokens))):
            if not tokens[i].isnumeric():
                raise WrongStrategyString(self.name, tokens)
        
        if len(tokens) < 3:
            raise IncompleteStrategyError(self.name, tokens)
        
        for i in range(3):
            index = int(tokens[0])
            if index < 0 or index >= 3:
                raise WrongStrategyValue(self.name, index)
            self.strategy.append(index)
            tokens.pop(0)
        
        if len(tokens) > 0:
            s = f"WARNING : ignoring additional strategy inputs for {self.name} ("
            while len(tokens) > 0:
                s += tokens[0]
                tokens.pop(0)
                if len(tokens) > 0:
                    s += " "
            s += ")"
            print(s)

class Ronflex(Pokemon):
    def __init__(self, level):
        super().__init__("Ronflex", level)
    
    def setup(self):
        self.hp.setBase(60)
        self.atk.setBase(45)
        self.dfe.setBase(30)

        self.moves.append(Headbutt())
        self.moves.append(Sleep())
        self.moves.append(Snore())

class Dracofeu(Pokemon):
    def __init__(self, level):
        super().__init__("Dracofeu", level)
    
    def setup(self):
        self.hp.setBase(50)
        self.atk.setBase(55)
        self.dfe.setBase(35)
        
        self.moves.append(Ember())
        self.moves.append(Reinforce())
        self.moves.append(Roar())

class Florizarre(Pokemon):
    def __init__(self, level):
        super().__init__("Florizarre", level)
    
    def setup(self):
        self.hp.setBase(45)
        self.atk.setBase(45)
        self.dfe.setBase(35)
        
        self.moves.append(Drain())
        self.moves.append(SleepPowder())
        self.moves.append(Growl())

class Tortank(Pokemon):
    def __init__(self, level):
        super().__init__("Tortank", level)
    
    def setup(self):
        self.hp.setBase(45)
        self.atk.setBase(40)
        self.dfe.setBase(35)
        
        self.moves.append(WaterCanon())
        self.moves.append(Carapace())
        self.moves.append(Protect())