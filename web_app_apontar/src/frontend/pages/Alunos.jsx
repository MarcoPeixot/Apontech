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
  Button,
  TextField,
  Dialog,
  DialogActions,
  DialogContent,
  DialogTitle,
} from "@mui/material";
import { Delete, Edit, Add } from "@mui/icons-material";
import FingerprintIcon from "@mui/icons-material/Fingerprint";
import { FaHome, FaUserGraduate, FaChalkboardTeacher, FaClock, FaUserFriends, FaSignOutAlt } from "react-icons/fa";
import { Link } from "react-router-dom";
import { fetchAlunos, createAluno, updateAluno, deleteAluno } from "../../data/services/alunoServices";
import "../../assets/styles/Alunos.css";

export const Alunos = () => {
  const [alunos, setAlunos] = useState([]); // Estado para armazenar os alunos
  const [filter, setFilter] = useState(""); // Estado para armazenar o filtro
  const [open, setOpen] = useState(false); // Controle do modal
  const [isEditing, setIsEditing] = useState(false); // Indica se estamos editando um aluno
  const [novoAluno, setNovoAluno] = useState({
    id: "",
    nome: "",
    cpf: "",
    data: "",
    responsavel: "",
    contato: "",
    tipo: "",
    digitais: [],
  });

  // Carregar alunos do backend ao montar o componente
  useEffect(() => {
    const loadAlunos = async () => {
      const data = await fetchAlunos();
      setAlunos(data || []);
    };
    loadAlunos();
  }, []);

  // Abrir o modal para criar um novo aluno
  const handleOpen = () => {
    setNovoAluno({
      id: "",
      nome: "",
      cpf: "",
      data: "",
      responsavel: "",
      contato: "",
      tipo: "",
      digitais: [],
    });
    setIsEditing(false);
    setOpen(true);
  };

  // Abrir o modal para editar um aluno existente
  const handleEdit = (aluno) => {
    setNovoAluno(aluno);
    setIsEditing(true);
    setOpen(true);
  };

  // Fechar o modal
  const handleClose = () => setOpen(false);

  // Salvar ou editar aluno
  const handleSaveAluno = async () => {
    if (isEditing) {
      await updateAluno(novoAluno.id, novoAluno); // Atualizar aluno existente
    } else {
      await createAluno(novoAluno); // Criar um novo aluno
    }
    const updatedAlunos = await fetchAlunos(); // Atualizar a lista de alunos
    setAlunos(updatedAlunos);
    handleClose();
  };

  // Atualizar os campos do formulário
  const handleChange = (e) => {
    const { name, value } = e.target;
    setNovoAluno((prevState) => ({ ...prevState, [name]: value }));
  };

  // Excluir aluno com confirmação
  const handleDelete = async (id) => {
    const confirmDelete = window.confirm("Tem certeza que deseja excluir este aluno?");
    if (confirmDelete) {
      await deleteAluno(id); // Excluir aluno no banco
      const updatedAlunos = await fetchAlunos(); // Recarregar os alunos
      setAlunos(updatedAlunos);
    }
  };

  // Filtrar alunos por nome ou CPF
  const alunosFiltrados = alunos.filter(
    (aluno) =>
      aluno.nome.toLowerCase().includes(filter.toLowerCase()) ||
      aluno.cpf.includes(filter)
  );

  return (
    <div className="alunos-container">
      {/* Sidebar */}
      <aside className="sidebar">
        <ul>
          <li>
            <FaHome className="icon" /> <Link to="/home">Home</Link>
          </li>
          <li>
            <FaUserGraduate className="icon" /> <Link to="/alunos">Alunos</Link>
          </li>
          <li>
            <FaChalkboardTeacher className="icon" />{" "}
            <Link to="/professores">Professores</Link>
          </li>
          <li>
            <FaClock className="icon" />{" "}
            <Link to="/presenca">Marcação de Presença</Link>
          </li>
          <li>
            <FaUserFriends className="icon" />{" "}
            <Link to="/visitantes">Visitantes</Link>
          </li>
          <li>
            <FaSignOutAlt className="icon" /> <Link to="/sair">Sair</Link>
          </li>
        </ul>
      </aside>

      {/* Conteúdo Principal */}
      <main className="main-content-aluno">
        <h1>Gestão de Alunos</h1>

        {/* Campo de Filtro */}
        <TextField
          label="Buscar por nome ou CPF"
          variant="outlined"
          style={{
            marginBottom: "10px",
            width: "80%",
          }}
          value={filter}
          onChange={(e) => setFilter(e.target.value)}
        />

        {/* Botão para criar novo aluno */}
        <Button
          variant="contained"
          style={{
            backgroundColor: "#B31419",
            color: "white",
            marginLeft: "83.5%",
            marginBottom: "1%",
          }}
          onClick={handleOpen}
        >
          Criar Novo Aluno
        </Button>

        {/* Tabela de Alunos */}
        <TableContainer component={Paper}>
          <Table>
            <TableHead>
              <TableRow>
                <TableCell>ID do Aluno</TableCell>
                <TableCell>Nome Completo</TableCell>
                <TableCell>CPF</TableCell>
                <TableCell>Data Nascimento</TableCell>
                <TableCell>Responsável</TableCell>
                <TableCell>Contato do Responsável</TableCell>
                <TableCell>Tipo Acesso</TableCell>
                <TableCell>Ações</TableCell>
              </TableRow>
            </TableHead>
            <TableBody>
              {alunosFiltrados.map((aluno) => (
                <TableRow key={aluno.id}>
                  <TableCell>{aluno.id}</TableCell>
                  <TableCell>{aluno.nome}</TableCell>
                  <TableCell>{aluno.cpf}</TableCell>
                  <TableCell>{aluno.data}</TableCell>
                  <TableCell>{aluno.responsavel}</TableCell>
                  <TableCell>{aluno.contato}</TableCell>
                  <TableCell>{aluno.tipo}</TableCell>
                  <TableCell>
                    <IconButton color="primary" onClick={() => handleEdit(aluno)}>
                      <Edit />
                    </IconButton>
                    <IconButton color="error" onClick={() => handleDelete(aluno.id)}>
                      <Delete />
                    </IconButton>
                  </TableCell>
                </TableRow>
              ))}
            </TableBody>
          </Table>
        </TableContainer>

        {/* Modal de Criação/Edição */}
        <Dialog open={open} onClose={handleClose}>
          <DialogTitle>{isEditing ? "Editar Aluno" : "Criar Novo Aluno"}</DialogTitle>
          <DialogContent>
            <TextField name="nome" label="Nome Completo" fullWidth value={novoAluno.nome} onChange={handleChange} />
            <TextField name="cpf" label="CPF" fullWidth value={novoAluno.cpf} onChange={handleChange} />
            <TextField name="data" label="Data Nascimento" fullWidth value={novoAluno.data} onChange={handleChange} />
            <TextField name="responsavel" label="Responsável" fullWidth value={novoAluno.responsavel} onChange={handleChange} />
            <TextField name="contato" label="Contato" fullWidth value={novoAluno.contato} onChange={handleChange} />
            <TextField name="tipo" label="Tipo Acesso" fullWidth value={novoAluno.tipo} onChange={handleChange} />
          </DialogContent>
          <DialogActions>
            <Button onClick={handleClose} color="secondary">
              Cancelar
            </Button>
            <Button onClick={handleSaveAluno} color="primary">
              Salvar
            </Button>
          </DialogActions>
        </Dialog>
      </main>
    </div>
  );
};

export default Alunos;
