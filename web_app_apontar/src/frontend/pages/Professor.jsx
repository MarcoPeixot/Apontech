<main className="main-content-professores">
  <h1>Gestão de Professores</h1>
  <div className="filter-and-button-container">
    <TextField
      className="filter-input"
      label="Buscar por nome ou CPF"
      variant="outlined"
      value={filter}
      onChange={(e) => setFilter(e.target.value)}
    />
    <Button
      className="create-button"
      variant="contained"
      onClick={handleOpen}
    >
      Criar Novo Professor
    </Button>
  </div>

  <TableContainer component={Paper}>
    <Table>
      <TableHead>
        <TableRow>
          <TableCell>ID</TableCell>
          <TableCell>Nome</TableCell>
          <TableCell>CPF</TableCell>
          <TableCell>Data de Registro</TableCell>
          <TableCell>Horário Entrada</TableCell>
          <TableCell>Horário Saída</TableCell>
          <TableCell>Ações</TableCell>
        </TableRow>
      </TableHead>
      <TableBody>
        {professoresFiltrados.map((professor) => (
          <TableRow key={professor.id}>
            <TableCell>{professor.id}</TableCell>
            <TableCell>{professor.nome}</TableCell>
            <TableCell>{professor.cpf}</TableCell>
            <TableCell>{professor.dataRegistro}</TableCell>
            <TableCell>
              {professor.horarioEntrada || "Não registrado"}
            </TableCell>
            <TableCell>
              {professor.horarioSaida || "Não registrado"}
            </TableCell>
            <TableCell>
              <IconButton
                color="primary"
                onClick={() => handleEdit(professor)}
              >
                <Edit />
              </IconButton>
              <IconButton
                color="error"
                onClick={() => handleDelete(professor.id)}
              >
                <Delete />
              </IconButton>
            </TableCell>
          </TableRow>
        ))}
      </TableBody>
    </Table>
  </TableContainer>
</main>
