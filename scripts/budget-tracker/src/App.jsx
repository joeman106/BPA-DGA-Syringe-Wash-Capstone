import { Routes, Route, useNavigate } from 'react-router';
import Dashboard from './pages/Dashboard.jsx'; 
import ComponentInputPage from './pages/ComponentInputPage.jsx';
import './App.css'

function App() {

  const[manifest, setManifest] = useState(initialManifest);

  return(
    <>
    <Routes>
    <Route
      path="/" element={<Dashboard/>}
    />

    <Route
      path="/add-component"
      element={<ComponentInputPage/>}
      />
    </Routes>
    </>
  )
}


export default App
