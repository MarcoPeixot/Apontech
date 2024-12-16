import React from "react";
import "../../assets/styles/Professor.css"; // Importa o CSS do Webcrumbs


const Professor = () => {
  return (
    <div id="webcrumbs">
      <div className="w-[1280px] bg-neutral-50 shadow rounded-lg mx-auto mt-6">
        <div className="flex">
          {/* Sidebar */}
          <aside className="w-[250px] bg-red-600 text-white p-[20px] border-r border-neutral-200">
            <ul className="list-none p-0">
              <li className="mb-[20px] flex items-center">
                <span className="material-symbols-outlined mr-[10px] text-white">
                  home
                </span>
                <a href="/home" className="font-bold no-underline text-white hover:text-neutral-200">
                  Home
                </a>
              </li>
              <li className="mb-[20px] flex items-center">
                <span className="material-symbols-outlined mr-[10px] text-white">
                  school
                </span>
                <a href="/alunos" className="font-bold no-underline text-white hover:text-neutral-200">
                  Alunos
                </a>
              </li>
              <li className="mb-[20px] flex items-center">
                <span className="material-symbols-outlined mr-[10px] text-white">
                  person_2
                </span>
                <a href="/professores" className="font-bold no-underline text-white hover:text-neutral-200">
                  Professores
                </a>
              </li>
            </ul>
          </aside>

          {/* Conteúdo Principal */}
          <main className="w-full p-6">
            <header className="flex justify-between items-center mb-6">
              <h1 className="text-2xl font-bold">Gestão de Professores</h1>
              <button className="bg-red-500 text-white px-4 py-2 rounded hover:bg-red-700">
                + Adicionar Professor
              </button>
            </header>

            <div className="bg-white shadow rounded-lg p-4">
              <table className="w-full border-collapse">
                <thead>
                  <tr className="bg-gray-200">
                    <th className="p-3 text-left">ID</th>
                    <th className="p-3 text-left">Nome</th>
                    <th className="p-3 text-left">Responsável</th>
                    <th className="p-3 text-left">Contato</th>
                    <th className="p-3 text-left">Ações</th>
                  </tr>
                </thead>
                <tbody>
                  {Array.from({ length: 8 }).map((_, index) => (
                    <tr key={index} className={index % 2 === 0 ? "bg-neutral-100" : "bg-neutral-50"}>
                      <td className="p-3">#73003</td>
                      <td className="p-3">Zé da Manga</td>
                      <td className="p-3">12/11/2024</td>
                      <td className="p-3">08:43 - 16:34</td>
                      <td className="p-3">
                        <button className="text-blue-500 hover:text-blue-700">Editar</button>
                        <button className="text-red-500 hover:text-red-700 ml-2">Excluir</button>
                      </td>
                    </tr>
                  ))}
                </tbody>
              </table>
            </div>
          </main>
        </div>
        <footer className="bg-neutral-100 text-center p-4 text-gray-600">APONTECH</footer>
      </div>
    </div>
  );
};

export default Professor;
