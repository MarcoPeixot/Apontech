import React, { useState, useEffect } from "react";
import {
  Table,
  TableBody,
  TableCell,
  TableContainer,
  TableHead,
  TableRow,
  Paper,
  IconButton,
  Tooltip,
  TextField,
} from "@mui/material";
import { CheckCircle, Cancel } from "@mui/icons-material";
import * as XLSX from 'xlsx';
import "../../assets/styles/Presenca.css";

const Presenca = () => {
  const [filter, setFilter] = useState("");
  const [registros, setRegistros] = useState([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState(null);

  // Função para buscar os registros de acesso
  const fetchAcessos = async () => {
    try {
      const response = await fetch('http://localhost:3000/api/acesso');
      if (!response.ok) {
        throw new Error('Erro ao buscar dados');
      }
      const data = await response.json();
      
      // Transformar os dados para o formato de exibição
      const formattedData = data.map(registro => ({
        id: registro.id,
        idPessoa: registro.id_pessoa,
        nome: registro.pessoa.nome,
        tipoAcesso: registro.tipo_acesso,
        data: new Date(registro.data).toLocaleDateString(),
        entrada: registro.horario_entrada,
        saida: registro.horario_saida,
        status: registro.horario_entrada && registro.horario_saida ? 'completo' : 'parcial'
      }));
      
      setRegistros(formattedData);
    } catch (err) {
      setError(err.message);
    } finally {
      setLoading(false);
    }
  };

  useEffect(() => {
    fetchAcessos();
  }, []);

  // Filtro por nome
  const registrosFiltrados = registros.filter((registro) =>
    registro.nome.toLowerCase().includes(filter.toLowerCase())
  );

  // Função para baixar os dados em XLSX
  const downloadXLSX = () => {
    const dadosParaExcel = registrosFiltrados.map(registro => ({
      'ID': registro.id,
      'Nome': registro.nome,
      'Data': registro.data,
      'Tipo de Acesso': registro.tipoAcesso,
      'Horário de Entrada': registro.entrada || '-',
      'Horário de Saída': registro.saida || '-',
      'Status': registro.status === 'completo' ? 'Presente' : 'Presença Parcial'
    }));
    
    const ws = XLSX.utils.json_to_sheet(dadosParaExcel);
    const wb = XLSX.utils.book_new();
    XLSX.utils.book_append_sheet(wb, ws, "Registros de Acesso");
    const nomeArquivo = `registros_acesso_${new Date().toISOString().split('T')[0]}.xlsx`;
    XLSX.writeFile(wb, nomeArquivo);
  };

  // Função para renderizar o status do acesso
  const renderStatus = (status) => {
    if (status === 'completo') {
      return (
        <Tooltip title="Entrada e Saída Registradas">
          <IconButton size="small">
            <CheckCircle color="success" />
          </IconButton>
        </Tooltip>
      );
    }
    return (
      <Tooltip title="Apenas Entrada Registrada">
        <IconButton size="small">
          <Cancel color="warning" />
        </IconButton>
      </Tooltip>
    );
  };

  if (loading) return <div>Carregando...</div>;
  if (error) return <div>Erro: {error}</div>;

  return (
    <div className="presenca-container">
      <main className="main-content">
        <header className="header-container">
          <div className="flex gap-4 items-center">
            <TextField
              label="Filtrar por nome"
              variant="outlined"
              size="small"
              value={filter}
              onChange={(e) => setFilter(e.target.value)}
              className="min-w-[200px]"
            />
          </div>
          <button 
            className="add-aluno-button" 
            onClick={downloadXLSX}
          >
            Baixar Relatório
          </button>
        </header>
         
        <TableContainer component={Paper}>
          <Table>
            <TableHead>
              <TableRow>
                <TableCell style={{ fontWeight: "bold" }}>Nome</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Data</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Tipo de Acesso</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Entrada</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Saída</TableCell>
                <TableCell style={{ fontWeight: "bold" }}>Status</TableCell>
              </TableRow>
            </TableHead>
            <TableBody>
              {registrosFiltrados.map((registro) => (
                <TableRow key={registro.id}>
                  <TableCell>{registro.nome}</TableCell>
                  <TableCell>{registro.data}</TableCell>
                  <TableCell>{registro.tipoAcesso}</TableCell>
                  <TableCell>{registro.entrada || '-'}</TableCell>
                  <TableCell>{registro.saida || '-'}</TableCell>
                  <TableCell>{renderStatus(registro.status)}</TableCell>
                </TableRow>
              ))}
            </TableBody>
          </Table>
        </TableContainer>
      </main>
    </div>
  );
};

export default Presenca;