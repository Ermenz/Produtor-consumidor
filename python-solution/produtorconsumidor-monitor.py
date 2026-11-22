import threading, time, random


class Buffer:
    def __init__(self, limite):  #construtor do buffer
        self.limite = limite #limite do vetor-buffer

        #buffer em vetor
        self.buffer = []

        #lock setado
        self.lock = threading.Lock()

        #condições setadas para as duas situações necessárias no produtor e consumidor
        self.nao_vazio = threading.Condition(self.lock)
        self.nao_cheio = threading.Condition(self.lock)

    def produzir(self, item): #função buffer de produzir item
            with self.lock:
                while len(self.buffer) >= self.limite:
                    self.nao_cheio.wait()   #espera haver espaçO

                self.buffer.append(item)   #adiciona
                print(f'Produziu {item} no Buffer: {self.buffer}') #

                self.nao_vazio.notify()  #acorda consumidor

    def consumir(self): #função buffer de consumir item
        with self.lock:
            while len(self.buffer) == 0:
                self.nao_vazio.wait()   #espera ter item

            print(f"[Buffer ANTES] {self.buffer} (len={len(self.buffer)})")
            item = self.buffer.pop(0) #retira primeiro item como seria numa fila (FIFO) thx apoly s2

            print(f'[Buffer DePOIS] Consumiu {item} no Buffer: {self.buffer}') #

            self.nao_cheio.notify() #acorda produtor

            return item

def produtor(buffer, id_p, tempo_max=0.15):
    for i in range(5):
        item = f"P{id_p}-{i}"     #definindo string do item para ser adicionado
        
        buffer.produzir(item)     #<----- produz

        time.sleep(random.uniform(0.05, tempo_max))  #sleep assimétrico para o buffer encher!!!! produtor rápido! ~0.10

def consumidor(buffer, id_c, tempo_max=0.6):
    for _ in range(5):
        item = buffer.consumir()   #<----- consome
        print(f"[Consumidor {id_c}] processou {item}")

        time.sleep(random.uniform(0.4, tempo_max))  #consumidor lento! ~0.50


if __name__ == "__main__":
    #cria buffer e limita capacidade de 3 nele
    buffer = Buffer(limite=3)

    #define 2 threads
    t1 = threading.Thread(target=produtor, args=(buffer, 1))
    t2 = threading.Thread(target=consumidor, args=(buffer, 1))

    t1.start(); t2.start() 
    t1.join();  t2.join()


