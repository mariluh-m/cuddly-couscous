# Competição de Descascar Camarão

## Integrantes
- Dara Rech Fritzen
- Marina Luiza Marques

## Descrição do sistema
Sistema em linguagem C para gerenciar uma competição de descascamento de camarões. A competição possui duas equipes, com quatro participantes em cada uma. São realizadas quatro partidas de dez minutos. Em cada partida, um participante de cada equipe compete, e o resultado é registrado em gramas. A classificação é calculada pela soma dos resultados das quatro partidas.

## Como compilar e executar
O projeto pode ser compilado com GCC em Linux, Windows com MinGW ou em ambiente online compatível.
Comando:
```bash
gcc main.c participantes.c jogos.c arquivos.c entrada.c -o competicao -Wall -Wextra -std=c11
```
No Linux/macOS, executar com:
```bash
./competicao
```
No Windows, executar com:
```bash
competicao.exe
```

## Módulos do projeto
| Arquivo | Responsabilidade |
|---------|------------------|
| main.c | Menu principal e fluxo do programa |
| participantes.h | Struct `Participante`, constantes e protótipos |
| participantes.c | Cadastro, listagem, busca, alteração e exclusão de participantes |
| jogos.h | Struct `Jogo`, constantes e protótipos|		
| jogos.c | Cadastro, listagem, busca, alteração, exclusão e classificação das partidas |
| arquivos.h | Protótipos de salvamento e carregamento |
| arquivos.c| Leitura e gravação dos arquivos de texto |
| entrada.h | Protótipos das funções de leitura |
| entrada.c | Leitura e validação de textos, inteiros e valores não negativos |

## Principais structs utilizadas
Participante:
- `id`: identificador único do participante.
- `nome`: nome do participante.
- `equipe`: equipe 1 ou 2.
- `ativo`: indica se o cadastro está ativo.
- 
Jogo:
- `id`: identificador único da partida.
- `idParticipanteA`: ID do participante da equipe 1.
- `idParticipanteB`: ID do participante da equipe 2.
- `gramasA`: resultado da equipe 1 em gramas.
- `gramasB`: resultado da equipe 2 em gramas.
- `ativo`: indica se a partida está ativa.

## Principais funções
- `cadastrarParticipante`, `listarParticipantes`, `buscarParticipante`, `alterarParticipante`, `excluirParticipante`.
- `cadastrarJogo`, `listarJogos`, `buscarJogo`, `alterarJogo`, `excluirJogo`.
- `classificacao`: soma os resultados e apresenta a classificação parcial ou final.
- `salvarDados` e `carregarDados`: persistem e recuperam as informações.
- `lerTexto`, `lerInteiro` e `lerRealNaoNegativo`: fazem a leitura e validação das entradas.

## Arquivos utilizados para armazenamento
- `participantes.txt`: armazena os participantes e o próximo ID disponível.
- `jogos.txt`: armazena as partidas, os participantes envolvidos, os resultados e o próximo ID disponível.
- Os arquivos são lidos quando o programa inicia e atualizados ao escolher salvar ou sair.

## Regras de negócio implementadas
- Existem duas equipes: equipe 1 e equipe 2.
- Cada equipe pode ter no máximo quatro participantes ativos.
- O sistema permite cadastrar até oito participantes ativos.
- São permitidas até quatro partidas ativas.
- Cada partida relaciona um participante da equipe 1 e um da equipe 2.
- Um participante não pode aparecer em mais de uma partida ativa.
- Os resultados são informados em gramas e não podem ser negativos.
- A classificação soma os gramas das partidas cadastradas.
- O resultado só é declarado final quando existem quatro partidas ativas.
- Ao excluir uma partida, os participantes daquela partida ficam disponíveis novamente.
- Não é permitido excluir um participante que esteja associado a uma partida ativa.
- Os IDs são incrementais e não são reutilizados durante o funcionamento normal do programa.

## Principais decisões tomadas durante o desenvolvimento
- A duração de cada partida é de dez minutos. O tempo é controlado pelo organizador; o sistema registra os resultados informados após a disputa, mas não possui cronômetro automático.
- O resultado da equipe corresponde à quantidade de gramas descascada pelo participante daquela equipe na partida.
- Foram usados arquivos de texto em vez de banco de dados, conforme a proposta.
- As funções foram separadas em módulos para facilitar a manutenção.
- O módulo `entrada` centraliza a leitura e a validação de dados.
- Os arquivos de dados de exemplo incluídos no repositório podem ser substituídos pelos dados reais da competição.

## Registro do uso de ferramentas de IA
Foi utilizado o ChatGPT (OpenAI) como ferramenta de apoio para estruturar o projeto, auxiliar na elaboração e revisão do código, identificar possíveis erros e organizar a documentação. O código deve ser revisado, compreendido, adaptado e testado pelo(a) estudante antes da entrega.
