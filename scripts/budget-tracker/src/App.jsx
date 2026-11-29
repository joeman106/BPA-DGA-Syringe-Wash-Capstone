import { useState, useEffect } from 'react'
import { Routes, Route, useNavigate } from 'react-router';
import EditorLogin from './components/EditorLogin.jsx';
import Dashboard from './pages/Dashboard.jsx'; 
import ComponentInputPage from './pages/ComponentInputPage.jsx';
import ManifestPage from './pages/ManifestPage.jsx';
import { supabase } from './services/supabaseClient.js'
import { addComponent, updateComponent, updateComponentQuantity } from './utils/manifest.js';
import './App.css'

function App() {

  //Initialize persistent manifest state which uses supabase
  const [manifest, setManifest] = useState([]);
  const [isLoading, setIsLoading] = useState(true);
  const [loadError, setLoadError] = useState(null);

  //Load the manifest from the supabase client
  useEffect(() => {
    let cancelled = false;

    async function loadManifest() {
      try {
        const { data, error } = await supabase
          .from('Components')
          .select(`
            id:cID,
            name:cName,
            status:cStatus,
            category:cCategory,
            quantity:cQuantity,
            estUnitPriceCents:cEstUnitPriceCents,
            actUnitPriceCents:cActUnitPriceCents,
            componentDocURL:cDocURL
          `);

        if (error) throw error;

        if (!cancelled) {
          setManifest(data ?? []);
        }
      } catch (error) {
        if (!cancelled) {
          setLoadError(error.message ?? 'Unable to load the manifest.');
        }
      } finally {
        if (!cancelled) {
          setIsLoading(false);
        }
      }
    }

    loadManifest();

    return () => {
      cancelled = true;
    };
  }, []);

  const addComponentHandler = (newComponent) => {
    setManifest(prev => addComponent(prev, newComponent));
  };

  const updateComponentHandler = (updatedComponent) => {
    setManifest(prev => updateComponent(prev, updatedComponent));
  };

  const adjustQuantityHandler = (componentID, qtyUpdateAmt) => {
    setManifest(prev => updateComponentQuantity(prev, componentID, qtyUpdateAmt));
  };

  if (isLoading) {
    return <p>Loading manifest... </p>
  }

  if (loadError) {
    return (
      <div role="load-err-alert">
        <p>Could not load manifest: {loadError}</p>
        <p>If this is a persistent issue, please send a message to the Discord</p>
        <button onClick={() => window.location.reload()}>
          Retry?
        </button>
      </div>
    )
  }

  return(
    <>
    <EditorLogin/>
    <Routes>
    <Route
      path="/" 
      element={<Dashboard
                  manifest={manifest}
                  onAdjustQuantity={adjustQuantityHandler}
                />}
    />

    <Route
      path="/add-component"
      element={<ComponentInputPage
                  manifest={manifest}
                  onAddComponent={addComponentHandler}
                  onComponentUpdate ={updateComponentHandler}
                />}
      />

    <Route
      path="/manifest-view"
      element={<ManifestPage
                manifest={manifest}
                onAdjustQuantity={adjustQuantityHandler}
                onComponentUpdate={updateComponentHandler}
              />}
      />

    </Routes>
    </>
  )

}

export default App
