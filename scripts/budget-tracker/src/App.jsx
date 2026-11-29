import { useState, useEffect, useRef } from 'react'
import { Routes, Route } from 'react-router';
import EditorLogin from './components/EditorLogin.jsx';
import Dashboard from './pages/Dashboard.jsx'; 
import ComponentInputPage from './pages/ComponentInputPage.jsx';
import ManifestPage from './pages/ManifestPage.jsx';
import { fetchComponents, insertComponent, saveComponent, saveQuantity } from './services/manifestService.js';

import './App.css'

function App() {

  //Initialize persistent manifest state which uses supabase
  const [manifest, setManifest] = useState([]);
  const [isLoading, setIsLoading] = useState(true);
  const [loadError, setLoadError] = useState(null);
  const [writeError, setWriteError] = useState('');
  const pendingWrites = useRef(new Set());

  //Load the manifest from the supabase client
  useEffect(() => {
    let cancelled = false;

    async function loadManifest() {
      try {
        const data = await fetchComponents();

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

  const addComponentHandler = async (newComponent) => {
    if (pendingWrites.current.has(newComponent.id)) throw new Error('This component is already being saved.');
    pendingWrites.current.add(newComponent.id);
    try {
      const saved = await insertComponent(newComponent);
      setManifest(prev => [...prev, saved]);
      return saved;
    } finally {
      pendingWrites.current.delete(newComponent.id);
    }
  };

  const updateComponentHandler = async (updatedComponent) => {
    if (pendingWrites.current.has(updatedComponent.id)) throw new Error('Wait for the current save to finish.');
    pendingWrites.current.add(updatedComponent.id);
    try {
      const saved = await saveComponent(updatedComponent);
      setManifest(prev => prev.map(item => item.id === saved.id ? saved : item));
      return saved;
    } finally {
      pendingWrites.current.delete(updatedComponent.id);
    }
  };

  const adjustQuantityHandler = async (componentID, qtyUpdateAmt) => {
    if (pendingWrites.current.has(componentID)) return false;
    pendingWrites.current.add(componentID);
    setWriteError('');
    try {
      const component = manifest.find(item => item.id === componentID);
      if (!component) throw new Error('Component not found. Refresh and try again.');
      if (!Number.isInteger(qtyUpdateAmt)) throw new Error('Invalid quantity adjustment.');
      const nextQuantity = component.quantity + qtyUpdateAmt;
      if (nextQuantity < 1) return false;
      const saved = await saveQuantity(componentID, component.quantity, nextQuantity);
      setManifest(prev => prev.map(item => item.id === saved.id ? saved : item));
      return true;
    } catch (error) {
      setWriteError(error.message ?? 'Could not save quantity.');
      return false;
    } finally {
      pendingWrites.current.delete(componentID);
    }
  };

  if (isLoading) {
    return <p>Loading manifest... </p>
  }

  if (loadError) {
    return (
      <div role="alert">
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
    {writeError && (
      <div role="alert">
        <p>{writeError}</p>
        <button type="button" onClick={() => setWriteError('')}>Dismiss</button>
      </div>
    )}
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
