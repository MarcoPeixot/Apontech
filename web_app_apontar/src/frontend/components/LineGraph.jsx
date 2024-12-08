import React, { useEffect, useState } from "react";
import { Line } from "react-chartjs-2";
import { supabase } from "../../supabaseClient";
import {
  Chart as ChartJS,
  CategoryScale,
  LinearScale,
  PointElement,
  LineElement,
  Title,
  Tooltip,
  Legend,
} from "chart.js";

ChartJS.register(CategoryScale, LinearScale, PointElement, LineElement, Title, Tooltip, Legend);

export const LineGraph = () => {
  const [chartData, setChartData] = useState(null);

  useEffect(() => {
    const fetchLineChartData = async () => {
      try {
        // Fazer a junção entre access_logs e pessoa, e filtrar somente os alunos
        const { data, error } = await supabase
          .from("access_logs")
          .select("created_at, pessoa(tipo_pessoa)")
          .eq("pessoa.tipo_pessoa", "Aluno");

        if (error) throw error;

        // Processar os dados para calcular acessos por dia da semana
        const accessByDay = {
          Segunda: 0,
          Terça: 0,
          Quarta: 0,
          Quinta: 0,
          Sexta: 0,
          Sábado: 0,
        };

        data.forEach(({ created_at }) => {
          const day = new Date(created_at).getDay(); // Obtemos o dia da semana (0 = Domingo, 6 = Sábado)
          const daysOfWeek = ["Domingo", "Segunda", "Terça", "Quarta", "Quinta", "Sexta", "Sábado"];
          if (daysOfWeek[day]) {
            accessByDay[daysOfWeek[day]]++;
          }
        });

        // Configurar os dados para o gráfico
        setChartData({
          labels: Object.keys(accessByDay).slice(1), // De Segunda a Sábado
          datasets: [
            {
              label: "Acessos de alunos por dia da semana",
              data: Object.values(accessByDay).slice(1),
              borderColor: "rgb(75, 192, 192)",
              tension: 0.4, // Suaviza a curva da linha
            },
          ],
        });
      } catch (error) {
        console.error("Erro ao buscar dados do Supabase:", error);
      }
    };

    fetchLineChartData();
  }, []);

  const options = {
    responsive: true,
    plugins: {
      legend: {
        display: true,
        position: "top",
      },
    },
  };

  return chartData ? <Line options={options} data={chartData} /> : <p>Carregando dados...</p>;
};
