  import React, { useState, useEffect } from "react";
  import { conectarClienteMQTT, publicarMensagem, inscreverNoTopico } from "../../assets/services/PublicarMensagemTopicos";
  import { supabase } from "../../supabaseClient";

  const MqttClient = () => {
    const [client, setClient] = useState(null);
    const [isConnected, setIsConnected] = useState(false);
    const [message, setMessage] = useState("");
    const [receivedMessages, setReceivedMessages] = useState([]);

    useEffect(() => {
      const mqttClient = conectarClienteMQTT(setClient, setIsConnected, setReceivedMessages);

      mqttClient.on("message", async (topic, payload) => {
        if (topic === "apontech/novoAcesso") {
          try {
            // Parse o JSON recebido
            const dataArray = JSON.parse(payload.toString());
            console.log("JSON recebido:", dataArray);
      
            // Verifique se o JSON é um array
            if (!Array.isArray(dataArray)) {
              console.error("O JSON recebido não é um array!");
              return;
            }
      
            // Itere sobre o array e processe cada item
            for (const data of dataArray) {
              // Verifique se os campos necessários estão presentes
              if (!data.horario || !data.id || !data.tipo_acesso) {
                console.error("Item do JSON não contém todos os campos necessários:", data);
                continue;
              }
      
              const { horario, id: id_pessoa, tipo_acesso } = data;
      
              // Verifique o último registro do usuário no banco de dados
              const { data: lastRecords, error: lastRecordError } = await supabase
                .from("access_logs")
                .select("tipo_horario")
                .eq("id_pessoa", id_pessoa)
                .order("created_at", { ascending: false })
                .limit(1);
      
              if (lastRecordError) {
                console.error("Erro ao buscar último registro no Supabase:", lastRecordError);
                continue;
              }
      
              // Determine se é entrada ou saída
              const lastTipoHorario = lastRecords?.[0]?.tipo_horario;
              const tipo_horario = lastTipoHorario === "entrada" ? "saída" : "entrada";
      
              // Salve o novo registro no banco de dados
              const { error } = await supabase
                .from("access_logs")
                .insert([{ horario, id_pessoa, tipo_acesso, tipo_horario }]);
      
              if (error) {
                console.error("Erro ao salvar no Supabase:", error);
              } else {
                console.log(`Registro de ${tipo_horario} salvo no Supabase:`, { horario, id_pessoa, tipo_acesso });
              }
            }
          } catch (err) {
            console.error("Erro ao processar a mensagem JSON:", err);
          }
        }
      });
      

      return () => {
        mqttClient.end();
      };
    }, []);

    const subscribeToTopic = () => {
      inscreverNoTopico(client, "apontech/novoAcesso");
    };

    const publishMessage = () => {
      publicarMensagem(client, "apontech/novoAcesso", message);
    };

    const registerNewUser = () => {
      publicarMensagem(client, "apontech/cadastro", "Cadastro da Digital");
    };

    const dataNewUsers = () => {
      if (client) {
        const data = {
          horario: "13:48",
          id: 68,
          tipo_acesso: "Cartão RFID",
        };
        const jsonData = JSON.stringify(data);
        publicarMensagem(client, "apontech/novoAcesso", jsonData);
        console.log(`JSON enviado ao tópico 'apontech/novoAcesso': ${jsonData}`);
      }
    };

    return (
      <div>
        <h1>React + MQTT + Supabase</h1>
        <p>Status: {isConnected ? "Conectado" : "Desconectado"}</p>

        <div>
          <input
            type="text"
            placeholder="Escreva sua mensagem"
            value={message}
            onChange={(e) => setMessage(e.target.value)}
          />
          <button onClick={publishMessage}>Publicar Mensagem</button>
          <button onClick={subscribeToTopic}>Inscrever-se no Tópico</button>
          <button onClick={registerNewUser}>Cadastrar nova digital</button>
          <button onClick={dataNewUsers}>JSON da sophia para o back</button>
        </div>

        <div>
          <h3>Mensagens Recebidas:</h3>
          <ul>
            {receivedMessages.map((msg, index) => (
              <li key={index}>
                <strong>Tópico:</strong> {msg.topic} | <strong>Mensagem:</strong> {msg.message}
              </li>
            ))}
          </ul>
        </div>
      </div>
    );
  };

  export default MqttClient;
