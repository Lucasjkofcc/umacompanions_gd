#include "Lore.hpp"

static constexpr int MEM = 3000; // metros com a Uma para liberar a memória dela (~1 min e meio correndo)

std::vector<LoreEntry> const& loreEntries() {
    static std::vector<LoreEntry> const all = {
        // ---------- História principal ----------
        {"prologo", "Prologo: Formula Superluminal", "", 0, {
            {"", "Academia Tracen, três da manhã. A luz do laboratório ainda está acesa."},
            {"tachyon", "Se a velocidade tem um limite, basta correr em um lugar onde o limite não existe. Elementar!"},
            {"cafe", "...Tachyon-san. A Amiga está dizendo para você não apertar esse botão."},
            {"urara", "Que botão bonito! Posso apertar?"},
            {"tachyon", "Urara-kun, espere, ainda falta calibr..."},
            {"", "Clic."},
            {"", "O mundo virou linhas, blocos e espinhos. E, em algum lugar, começou a tocar uma música."},
            {"cubo", "..."},
            {"tachyon", "Fascinante! Um habitante local. Quadrado. Ele avança sozinho e nunca, nunca para."},
            {"cafe", "Ele está oferecendo a pista dele. A Amiga entendeu. Eu também."},
            {"tachyon", "Perfeito! Cobaia Cúbica, empreste-nos o seu lugar. Cada metro corrido aqui nos leva para mais perto de casa!"},
        }},
        {"diario1", "Diario 1: O chao que nao para", "", 5000, {
            {"tachyon", "Diário de laboratório, primeiro registro. Neste mundo não se corre pelo chão: é o chão que corre."},
            {"tachyon", "Quem encosta em um espinho explode e volta ao começo. Sem dor, sem arranhões. Só a contagem de tentativas aumenta."},
            {"urara", "Então dá para perder quantas vezes quiser? Que lugar maravilhoso!"},
            {"tachyon", "...Anotação: a Urara-kun se adaptou em quatro segundos."},
        }},
        {"diario2", "Diario 2: O compasso", "", 15000, {
            {"tachyon", "Segundo registro. Os obstáculos não estão espalhados ao acaso. Eles seguem a música."},
            {"cafe", "Não é a música que segue a pista. É a pista que lembra da música."},
            {"tachyon", "E o que isso quer dizer?"},
            {"cafe", "Que alguém correu aqui antes de nós. Muitas vezes. Até o chão decorar os passos."},
            {"cubo", "..."},
            {"cafe", "...Ah. Então foi você."},
        }},
        {"diario3", "Diario 3: Portais", "", 30000, {
            {"tachyon", "Terceiro registro! Atravessei um portal e caí para cima. Atravessei outro e fiquei minúscula. Este lugar é o paraíso!"},
            {"cafe", "Você passou dez minutos entrando e saindo do mesmo portal."},
            {"tachyon", "Coleta de dados! E descobri o principal: cada portal troca a forma, mas nunca a velocidade de quem quer chegar."},
            {"tachyon", "Se eu alinhar portais suficientes, abro um que troca de mundo. Só preciso que todas se lembrem de por que correm."},
        }},
        {"diario4", "Diario 4: O que o cubo quer", "", 50000, {
            {"urara", "Cubinho, por que você nunca para de correr?"},
            {"cubo", "..."},
            {"urara", "Hmm. Hmm! Entendi!"},
            {"tachyon", "Entendeu o quê? Ele não emitiu um único som."},
            {"urara", "Ele disse que no fim de cada fase tem uma parede. E que, só por um instante, antes de começar a próxima, tudo fica quietinho."},
            {"urara", "E que era meio solitário chegar lá sozinho."},
            {"tachyon", "..."},
            {"tachyon", "Quarto registro. Sem dados hoje."},
        }},
        // ---------- Memórias (corra com cada uma) ----------
        {"mem-teio", "Tokai Teio: O quarto pulo", "teio", MEM, {
            {"teio", "Hehe! Viu esse pulo? É o Teio Step! Ninguém cai com tanto estilo quanto a Teio-sama!"},
            {"teio", "...Sabe, eu já quebrei a perna. Mais de uma vez. Todo mundo dizia que tinha acabado."},
            {"teio", "Aí eu chego aqui e, quando caio, volto ao começo na mesma hora. Sem hospital. Sem esperar."},
            {"teio", "Eu achei que ia adorar. Mas foi esperando que eu descobri o quanto queria correr."},
            {"teio", "Então não reclama da tentativa cem, tá? Levantar é a parte mais legal!"},
        }},
        {"mem-spe", "Special Week: Carta para a mamae", "spe", MEM, {
            {"spe", "Querida mamãe: estou em um lugar sem grama, sem cenoura e sem céu direito. Mas estou bem!"},
            {"spe", "Aqui a pista é sempre nova, igual a quando cheguei na Tracen e não conhecia ninguém."},
            {"spe", "Eu errei tudo no começo. Bati no primeiro espinho umas vinte vezes. Vinte e três."},
            {"spe", "Mas prometi que seria a melhor do Japão. Ser a melhor daqui também deve contar, né?"},
            {"spe", "P.S.: existe um bloco que parece um bolinho de arroz. Eu mordi. Não é."},
        }},
        {"mem-suzuka", "Silence Suzuka: A vista da frente", "suzuka", MEM, {
            {"suzuka", "Quando eu corro na frente, não há ninguém. Só a pista e o vento. É a vista que eu mais amo."},
            {"suzuka", "Aqui não há vento. Mas há a música, e um instante em que ela e os meus passos são a mesma coisa."},
            {"suzuka", "Um dia eu corri rápido demais, e o meu corpo não me acompanhou. Achei que nunca mais veria aquela paisagem."},
            {"suzuka", "Neste lugar, eu a vejo de novo a cada tentativa."},
            {"suzuka", "...Se você quiser, pode olhar também. Fique bem ao meu lado."},
        }},
        {"mem-mcqueen", "Mejiro McQueen: Dignidade", "mcqueen", MEM, {
            {"mcqueen", "Uma dama dos Mejiro mantém a elegância em qualquer situação. Inclusive de cabeça para baixo."},
            {"mcqueen", "Corridas longas exigem paciência. Quem se desespera no meio não vê o final. Isto vale para as suas fases também."},
            {"mcqueen", "E, para sua informação, eu não estava olhando para aquela moeda por parecer um doce."},
            {"mcqueen", "..."},
            {"mcqueen", "Era idêntica a um macaron. Não conte à Teio."},
        }},
        {"mem-oguri", "Oguri Cap: Fome", "oguri", MEM, {
            {"oguri", "Estou com fome."},
            {"oguri", "Quando eu era pequena, mal conseguia ficar em pé. A minha mãe cuidou das minhas pernas todos os dias."},
            {"oguri", "Por isso, só de conseguir correr, eu já fico feliz. Mesmo quando bato. Mesmo aqui."},
            {"oguri", "Cada tentativa é um milagre pequeno. Você já teve muitos hoje."},
            {"oguri", "...Estou com muita fome."},
        }},
        {"mem-golshi", "Gold Ship: A verdade (mentira)", "golshi", MEM, {
            {"golshi", "Finalmente a sós! Vou contar o segredo deste mundo: os espinhos são batatas pontudas. Eu plantei todos."},
            {"golshi", "Também sou eu que desenho as fases. E a música. E você. De nada!"},
            {"golshi", "...Tá, tá. A verdade verdadeira? Eu podia ter ido embora no primeiro dia. Achei a saída atrás de um bloco."},
            {"golshi", "Mas estava todo mundo correndo tão animado que eu fechei a porta e joguei a chave na lava."},
            {"golshi", "Não conta pra Tachyon. Ela está tão feliz com os cadernos dela!"},
        }},
        {"mem-kitasan", "Kitasan Black: Festival", "kitasan", MEM, {
            {"kitasan", "Essa batida! Parece um festival! Dá vontade de carregar um tambor nas costas!"},
            {"kitasan", "Eu cresci vendo a Teio-san correr. Quando ela caiu e voltou, eu chorei tanto que perdi a voz."},
            {"kitasan", "Decidi naquele dia: quero ser alguém que anima os outros só de continuar de pé."},
            {"kitasan", "Então conta comigo! Se você bater no mesmo lugar cinquenta vezes, eu torço cinquenta e uma!"},
        }},
        {"mem-tachyon", "Agnes Tachyon: Plano B", "tachyon", MEM, {
            {"tachyon", "Curioso sobre mim, cobaia? As minhas pernas são de vidro. Velozes o bastante para se quebrarem sozinhas."},
            {"tachyon", "Por isso existem dois planos. No Plano A, eu mesma chego além do limite."},
            {"tachyon", "No Plano B, outra chega no meu lugar, e eu anoto tudo da arquibancada."},
            {"tachyon", "Aqui as pernas nunca quebram. Não existe Plano B. Eu poderia correr para sempre."},
            {"tachyon", "...E é por isso que preciso voltar. Um limite que não existe não pode ser superado."},
        }},
        {"mem-cafe", "Manhattan Cafe: A Amiga", "cafe", MEM, {
            {"cafe", "Você já reparou que às vezes pula na hora certa sem saber por quê?"},
            {"cafe", "É a Amiga. Ela corre um pouco à sua frente. Sempre correu à minha."},
            {"cafe", "Eu passei a vida tentando alcançá-la. Ninguém mais a vê. Diziam que eu corria atrás de nada."},
            {"cafe", "Ontem eu vi o cubo desviar para deixar alguém passar."},
            {"cafe", "...Não havia ninguém lá. Eu servi dois cafés a mais."},
        }},
        {"mem-urara", "Haru Urara: Cento e treze", "urara", MEM, {
            {"urara", "Sabia que eu já corri mais de cem corridas? E ganhei... hmm... nenhuma!"},
            {"urara", "As pessoas perguntavam se eu não ficava triste. Mas elas estavam lá, torcendo! Como é que eu ia ficar triste?"},
            {"urara", "Esse lugar conta quantas vezes a gente tenta. Eu achei lindo! Alguém está contando!"},
            {"urara", "Quando o seu número ficar bem grandão, me mostra, tá? A gente comemora com cenoura!"},
        }},
        {"mem-rice", "Rice Shower: A rosa azul", "rice", MEM, {
            {"rice", "D-desculpa... foi por minha causa que você bateu naquele espinho? A Rice traz azar..."},
            {"rice", "Tem um livro que a Rice adora. Uma rosa azul que ninguém queria, até alguém levar para casa e ela florescer."},
            {"rice", "Aqui, quando a Rice corre, ninguém fica bravo. O cubo só... continua do lado dela."},
            {"rice", "Se a Rice conseguir chegar até o fim, você acha que alguém vai sorrir?"},
            {"rice", "...Obrigada. Então a Rice vai tentar mais uma vez!"},
        }},
        // ---------- Epílogo ----------
        {"epilogo", "Epilogo: A ultima parede", "", -1, {
            {"", "Onze memórias. Onze portais, alinhados no fim da pista. A música diminui até virar um sussurro."},
            {"tachyon", "Funciona! A Fórmula de Retorno funciona! Preparem-se para... hm. Cobaia Cúbica, você não vem?"},
            {"cubo", "..."},
            {"cafe", "Ele diz que alguém precisa ficar. As pistas esquecem a música se ninguém correr nelas."},
            {"teio", "Então a gente volta! Não é uma despedida, é um intervalo!"},
            {"urara", "Todo dia! Depois do treino! Eu trago cenoura!"},
            {"golshi", "Aliás, eu achei uma chave reserva. No meu bolso. Faz semanas."},
            {"tachyon", "...Você tinha uma CHAVE?!"},
            {"suzuka", "O portal fica aberto, então. Podemos ir e vir quando quisermos."},
            {"", "No fim da fase há uma parede. E, só por um instante, tudo fica quieto."},
            {"", "Mas agora, quando a próxima música começa, o cubo nunca mais larga sozinho."},
        }},
    };
    return all;
}
