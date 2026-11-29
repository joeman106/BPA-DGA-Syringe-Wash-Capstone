GRANT INSERT, UPDATE, DELETE
ON TABLE public."Components"
TO authenticated;

CREATE POLICY "Approved editor can insert components"
ON public."Components"
FOR INSERT
TO authenticated
WITH CHECK (auth.uid() = 'bf7fe71c-22f9-4cb0-a5f9-1a34dbd00be5'::uuid);

CREATE POLICY "Approved editor can update components"
ON public."Components"
FOR UPDATE
TO authenticated
USING (auth.uid() = 'bf7fe71c-22f9-4cb0-a5f9-1a34dbd00be5'::uuid)
WITH CHECK (auth.uid() = 'bf7fe71c-22f9-4cb0-a5f9-1a34dbd00be5'::uuid);

CREATE POLICY "Approved editor can delete components"
ON public."Components"
FOR DELETE
TO authenticated
USING (auth.uid() = 'bf7fe71c-22f9-4cb0-a5f9-1a34dbd00be5'::uuid);