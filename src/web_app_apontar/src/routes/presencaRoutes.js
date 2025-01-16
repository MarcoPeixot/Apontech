import express from 'express';
import {
  getPresencasPeriodo,
  getPresencasPessoa
} from '../controllers/presencaController.js';  // Note a extensão .js

const router = express.Router();

router.get('/pessoa/:id_pessoa', getPresencasPessoa);
router.get('/periodo', getPresencasPeriodo);

export default router;